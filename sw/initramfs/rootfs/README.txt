MySoft RV32IMA demo filesystem
==============================
This tiny tree ships inside the kernel's initramfs so the shell
commands have something to work on.

Try:
  ls /
  cat /etc/passwd
  grep -n root /etc/passwd
  tail -n 5 /var/log/system.log
  find /home -name "*.txt"