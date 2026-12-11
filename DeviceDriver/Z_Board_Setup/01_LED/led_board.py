import RPi.GPIO as GPIO

LED_PIN = 23  # BCM GPIO23 = Physical Pin 16

GPIO.setmode(GPIO.BCM)
GPIO.setup(LED_PIN, GPIO.OUT)

try:
    while True:
        cmd = input("Type 'on', 'off', or 'quit': ").strip().lower()

        if cmd == "on":
            GPIO.output(LED_PIN, GPIO.HIGH)
            print("LED is ON")
        elif cmd == "off":
            GPIO.output(LED_PIN, GPIO.LOW)
            print("LED is OFF")
        elif cmd == "quit":
            break
        else:
            print("Unknown command")

except KeyboardInterrupt:
    print("\nStopped")

finally:
    GPIO.output(LED_PIN, GPIO.LOW)
    GPIO.cleanup()
    print("GPIO cleaned up")
