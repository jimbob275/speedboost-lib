# Enables Dobby as BNM's hooking library by editing GlobalSettings.hpp
import re, sys
p = "BNM-Android/include/BNM/UserSettings/GlobalSettings.hpp"
s = open(p, encoding="utf-8").read()

# 1. uncomment the Dobby block
s, n1 = re.subn(r"// Dobby\n/\*\n(#include <dobby\.h>.*?)\*/\n", r"// Dobby\n\1", s, count=1, flags=re.S)
# 2. remove the dummy block (static_assert + empty hook functions)
s, n2 = re.subn(r"// Dummy\n.*?(?=#include <dlfcn\.h>)", "", s, count=1, flags=re.S)
if n1 != 1 or n2 != 1:
    sys.exit(f"patch failed (dobby={n1}, dummy={n2})")
open(p, "w", encoding="utf-8").write(s)
print("patched OK")
