import datetime as dt
import os
import shutil
import subprocess as sp
from sys import argv

# argv also includes path to script and we don't need that, so cut that out
if len(argv) - 1 < 5:
  print(f"usage: {argv[0]} [LIBENVY_VERSION] [LIBENVY_DEV_STAGE] [LIBENVY_CC] [LIBENVY_CC_VERSION] [BUILD_DIR]/include/Envy.h")
  print(f"note: THIS FILE IS ONLY MEANT TO BE USED WITH THE MAKEFILE. IF YOU'RE SEEING THIS MESSAGE, UNDO WHATEVER CHANGES THAT YOU'VE MADE NOW!")
  os.abort()

# default path
default_path = "./Include/Envy.h"

# definitions
definition_placeholders = {
  "<LIBENVY_VERSION>": argv[1],
  "<LIBENVY_DEV_STAGE>": argv[2],
  "<LIBENVY_CC>": argv[3],
  "<LIBENVY_CC_VERSION>": argv[4],
  "<LIBENVY_COMPILATION_DATE>": str(dt.datetime.now())
}

# helper: read file and then return it
def read_file(path = default_path):
  try:
    with open(path, "r") as f:
      return f.read()
  except Exception as e:
    print(f"cannot read {path}; exception = '{e}'")
    os.abort()

# replace 'definition_placeholders' in path's content with the right values
def form_definitions(path = default_path, target = "_"):
  if target == "_":
    print(f"target is unset, cannot continue")
    os.abort()

  contents = read_file(path)
  result = contents

  for defs_plh, defs_val in definition_placeholders.items():
    print(f"{defs_plh} = {defs_val}")
    result = result.replace(defs_plh, defs_val)

  print(f"writing result to {target}")

  try:
    with open(target, "w") as f:
      f.write(result)
  except Exception as e:
    print(f"cannot write to {target}; exception = '{e}'")
    os.abort()

if __name__ == '__main__':
  form_definitions(default_path, argv[5])
