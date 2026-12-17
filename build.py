# ساخت SahmManfi.exe:  pip install ziglang  سپس  python build.py
import subprocess, sys
data = open("index.html", "rb").read()
open("page.h", "w").write("static const unsigned char page[] = {%s};\n" % ",".join(map(str, data)))
subprocess.check_call([sys.executable, "-m", "ziglang", "cc", "-target", "x86_64-windows-gnu",
    "-municode", "-O2", "-s", "main.c", "-o", "SahmManfi.exe", "-lshell32", "-luser32",
    "-Wl,--subsystem,windows"])
