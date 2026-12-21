import subprocess
import re


def run(*command, env=None):
    command = [str(arg) for arg in command]
    result = subprocess.run(command, env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return result.stderr


def find_symbol_in_map_file(map_file: str, symbol: str):
    with open(map_file, 'r') as fmap:
        for line in fmap:
            if symbol in line:
                match = re.search('0x([0-9a-fA-F]+)', line)
                if match is not None:
                    return int(match.group(1), base=16)
    return None