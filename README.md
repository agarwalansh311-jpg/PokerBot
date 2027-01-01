# screenshot of code
![](<Screenshot 2026-12-21 164635.png>)

# details of the neural network
This is a code to train an AI to play poker.
It has 7 input neurons, 16 neurons in its first hidden layer and 8 neurons in its second hidden layer, and 3 neurons for the 3 outputs (fold, call, and raise) with the weights being 291 bytes.

# setup
Can be played using play.exe. It is only playable on windows. Please compile the code locally if you wish to run it on another operating system.

winner.txt is the weights that my run has provided, feel free to overwrite it on your local machine by running trainer.exe, it will not break anything, however make sure you update play.cpp with the new weights in order to use what you have trained.

# file breakdown
read trainer.cpp for source code (for how I trained the bot), run trainer.exe to train it yourself.
read play.cpp for source code (for how it plays you), run play.exe to play poker.
poker.h is a custom header file for storing the class and functions to make the other files less crowded.

# keep in mind
warnings can be ignored they cannot realistically happen in code as the maximum call_cost is 1000, an input of 5, chips has a maximum of 20,000, an input of 100, and same for pot. For information purposes, the warnings state that it is a narrowing conversion as the mentioned values are a short while the input array is a char array.

As of now, the code only supports single player (one person vs AI). If you find any issues in the card evaluation logic, please make a commit to the code or post the issue onto Github.

# AI usage
Assistance with the windows libraries

## Have fun!