# Arduino Micro s MIDIUSB: 1200bps touch casto selhava (USB neni v CDC rezimu).
# Reseni: manualni RESET, bez 1200bps touch - upload jde primo na zvoleny port.
Import("env")
import time

def delay_then_upload(source, target, env):
    # Vypnout automaticky 1200bps reset - pouzivame manualni RESET
    board = env.BoardConfig()
    upload = dict(board.get("upload", {}))
    upload["use_1200bps_touch"] = False
    upload["wait_for_upload_port"] = False
    board.update("upload", upload)

    print("")
    print(">>> Cekam 5 sekund - STISKNI RESET na desce! <<<")
    print("")
    time.sleep(5)

env.AddPreAction("upload", delay_then_upload)
