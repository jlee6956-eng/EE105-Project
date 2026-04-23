Overview

The Hand Gesture Calculator is a system that allows users to perform mathematical calculations using hand gestures. It uses a trained computer vision model to detect the number of fingers being held up and recognize gestures corresponding to mathematical operations.

The resulting expression is sent via serial communication to an Arduino Uno, which displays both the expression and the computed result on an LCD screen.

Features
- Finger counting using a trained model
- Gesture-based arithmetic operations (addition, subtraction, multiplication, division)
- Real-time expression construction
- Serial communication between computer and Arduino Uno
- LCD display output for both the expression and the result
- 
How It Works
1) A camera captures hand gestures in real time.
2) The trained model processes the input to by counting the number of fingers (numeric input)
3) Detects gestures representing mathematical operations
4) A mathematical expression is constructed from the inputs.
5) The expression is sent over serial communication to the Arduino Uno.
6) The Arduino displays the expression on an LCD and outputs the computed result.
