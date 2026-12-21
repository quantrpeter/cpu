#!/usr/bin/env python3
"""Boot the MySoft RV32IMA Linux kernel in the Verilator sim and drive the
interactive /init shell over its stdin/stdout.

Event-driven (not time-based): watches the UART output for the "mysoft#"
prompt and sends the next command when it appears, so it works regardless of
how slow the simulation boots.  Ends with `exit` (init writes SIMCTL -> the
sim exits 0).

Usage:
    python3 tools/linux_shell_test.py [--timeout SECONDS] [--max-cycles N]
                                      [--cmds "uname,info,amo,help,exit"]
"""
import argparse
import os
import select
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
SIM = os.path.join(ROOT, "obj_dir", "Vsoc")
KERNEL = os.path.join(ROOT, "build", "Image")
DTB = os.path.join(ROOT, "build", "soc.dtb")
PROMPT = b"mysoft#"
LOG = "/tmp/opencode/linux_shell_transcript.log"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--timeout", type=int, default=1500,
                    help="overall wall-clock deadline (s)")
    ap.add_argument("--max-cycles", default="3000000000")
    ap.add_argument("--cmds",
                    default=("uname,info,amo,pwd,ls /,cd /home/user,ls,"
                             "cat notes.txt,"
                             "grep -n TODO todo.txt,"
                             "tail -n 5 /var/log/system.log,"
                             "head -n 4 /etc/passwd,whoami,"
                             "echo hello from mysoft,wc notes.txt,"
                             "find /home,mkdir /tmp/demo,touch /tmp/demo/a.txt,"
                             "cp /etc/hostname /tmp/demo/a.txt,"
                             "mv /tmp/demo/a.txt /tmp/demo/b.txt,"
                             "rm -r /tmp/demo,ls /tmp,help,exit"))
    args = ap.parse_args()

    commands = [c for c in args.cmds.split(",") if c]
    cmd_idx = 0

    proc = subprocess.Popen(
        [SIM, "--kernel", KERNEL, "--dtb", DTB,
         "--max-cycles", args.max_cycles],
        stdin=subprocess.PIPE, stdout=subprocess.PIPE,
        stderr=subprocess.PIPE, bufsize=0,
    )

    log = open(LOG, "wb")
    buf = b""
    t0 = time.time()
    sent = []

    def elapsed():
        return time.time() - t0

    print(f"[driver] sim started (pid {proc.pid}); log -> {LOG}")
    sys.stdout.flush()

    try:
        while True:
            if elapsed() > args.timeout:
                print(f"\n[driver] OVERALL TIMEOUT after {elapsed():.0f}s")
                break
            if proc.poll() is not None:
                print(f"\n[driver] sim exited rc={proc.returncode} "
                      f"after {elapsed():.0f}s")
                break

            r, _, _ = select.select([proc.stdout], [], [], 1.0)
            if proc.stdout in r:
                chunk = os.read(proc.stdout.fileno(), 65536)
                if not chunk:
                    print("\n[driver] stdout EOF")
                    break
                buf += chunk
                log.write(chunk)
                log.flush()
                sys.stdout.write(chunk.decode(errors="replace"))
                sys.stdout.flush()

                # Send the next command whenever the prompt shows up.
                while PROMPT in buf and cmd_idx < len(commands):
                    buf = buf[buf.index(PROMPT) + len(PROMPT):]
                    cmd = commands[cmd_idx]
                    cmd_idx += 1
                    sent.append(cmd)
                    print(f"\n[driver {elapsed():6.1f}s] >> {cmd}")
                    sys.stdout.flush()
                    try:
                        proc.stdin.write((cmd + "\n").encode())
                        proc.stdin.flush()
                    except BrokenPipeError:
                        print("[driver] stdin broken (sim gone?)")
                        cmd_idx = len(commands)
                        break
                    time.sleep(0.3)
    finally:
        # Drain whatever is left.
        try:
            while True:
                r, _, _ = select.select([proc.stdout], [], [], 0.5)
                if proc.stdout not in r:
                    break
                chunk = os.read(proc.stdout.fileno(), 65536)
                if not chunk:
                    break
                log.write(chunk)
                sys.stdout.write(chunk.decode(errors="replace"))
        except Exception:
            pass
        log.close()
        try:
            proc.stdin.close()
        except Exception:
            pass
        err = b""
        try:
            err = proc.stderr.read()
        except Exception:
            pass
        if err:
            sys.stderr.write("\n[driver] sim stderr:\n")
            sys.stderr.write(err.decode(errors="replace"))

    print(f"\n[driver] commands sent: {sent}")
    print(f"[driver] final rc={proc.poll()}")


if __name__ == "__main__":
    main()