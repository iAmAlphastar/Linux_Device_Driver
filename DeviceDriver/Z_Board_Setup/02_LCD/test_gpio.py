import RPi.GPIO as GPIO
import time

GPIO.setwarnings(False)
GPIO.setmode(GPIO.BCM)

pins = {"RS": 26, "E": 19, "D4": 13, "D5": 6, "D6": 5, "D7": 20}

for name, pin in pins.items():
    GPIO.setup(pin, GPIO.OUT)

try:
    for name, pin in pins.items():
        print(f"Toggling {name} (GPIO {pin}) HIGH - check with multimeter")
        GPIO.output(pin, True)
        time.sleep(3)
        GPIO.output(pin, False)
        print(f"  {name} LOW")
        time.sleep(1)
except KeyboardInterrupt:
    pass
finally:
    GPIO.cleanup()
    print("Done")
