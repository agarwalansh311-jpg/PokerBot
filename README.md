# setup
Code to train an AI to play poker.
Can now be played using play.exe.
winner.txt is the weights that my run has provided, feel free to overwrite it on your local machine by running trainer.exe, it will not break anything, however make sure you update play.cpp with the new weights.
Apart from that no setup is required for only playing there is no setup at all

# screenshot
![alt text](<Screenshot 2026-12-21 164635.png>)

# file breakdown
read trainer.cpp for source code (for how I trained the bot), run trainer.exe to train.
read play.cpp for source code (for how it plays you), run play.exe to play.
poker.h is a custom header file for storing the class and functions to make the other files less crowded.

# extra detail
warnings can be ignored they cannot realistically happen is code as the maximum call_cost is 1000, an input of 5, chips has a maximum of 20,000, an input of 100, and same for pot.

## have fun!