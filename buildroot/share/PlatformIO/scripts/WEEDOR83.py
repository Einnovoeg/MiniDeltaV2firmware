import os
Import("env", "projenv")

# Relocate firmware from 0x08000000 to 0x08008000.
# Filter the define list first because newer SCons/Python releases reject
# in-place mutation while iterating over the original deque-backed container.
env['CPPDEFINES'] = [
    define for define in env['CPPDEFINES']
    if not (isinstance(define, tuple) and define and define[0] == "VECT_TAB_ADDR")
]
env['CPPDEFINES'].append(("VECT_TAB_ADDR", "0x08008000"))

custom_ld_script = os.path.abspath("buildroot/share/PlatformIO/ldscripts/WEEDOR83.ld")
for i, flag in enumerate(env["LINKFLAGS"]):
    if "-Wl,-T" in flag:
        env["LINKFLAGS"][i] = "-Wl,-T" + custom_ld_script
    elif flag == "-T":
        env["LINKFLAGS"][i + 1] = custom_ld_script

