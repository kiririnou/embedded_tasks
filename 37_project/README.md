# Safe

Application that imitates safe. Use encoder to enter the code.

Requiremets:
- use encoder to enter the password
- rotating encoder in one direction increments digit
- rotating in opposite direction confirms selected digit and moves to the next one (0 by default)
- overflowing (9->0) allows to select current digit from beggining
- encoder button resets whole password and start from the start
- uart logging
- limited attempts (up to 3). reset counts like a try
- expired attempts signal via buzzer and lock any action until board reboot
- correct password signals via buzzer and trigger servo
extra:
- 4 LEDs that indicate digit position that's being entered

Structure:
- utils
    - log
    - heartbeat
- hwl -- hardware abstraction
- safe
    - safe -- main app
    - all other modules handle harware components

Demo:
![Demo](assets/demo.gif)

![CLI](assets/cli.gif)

Scheme:
[Scheme](assets/scheme.png)
