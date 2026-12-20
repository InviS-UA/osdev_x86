import subprocess


def run(*command, env=None):
    command = [str(arg) for arg in command]
    result = subprocess.run(command, env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return result.stderr
