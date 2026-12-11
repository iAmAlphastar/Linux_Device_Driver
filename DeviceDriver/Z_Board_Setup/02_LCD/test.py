import RPi.GPIO as GPIO
import time

GPIO.setwarnings(False)
GPIO.setmode(GPIO.BCM)

pins = {
    "RS (GPIO26, RPi Pin37) -> LCD Pin4": 26,
    "E  (GPIO19, RPi Pin35) -> LCD Pin6": 19,
    "D4 (GPIO13, RPi Pin33) -> LCD Pin11": 13,
    "D5 (GPIO6,  RPi Pin31) -> LCD Pin12": 6,
    "D6 (GPIO5,  RPi Pin29) -> LCD Pin13": 5,
    "D7 (GPIO20, RPi Pin38) -> LCD Pin14": 20
}

for name, pin in pins.items():
    GPIO.setup(pin, GPIO.OUT)

try:
    for name, pin in pins.items():
        GPIO.output(pin, True)
        print(f"HIGH: {name}")
        print("Check 3.3V at this LCD pin. Press Enter...")
        input()
        GPIO.output(pin, False)
except KeyboardInterrupt:
    pass
finally:
    GPIO.cleanup()
    print("Done")
