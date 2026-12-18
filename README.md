# RC-cano
The cano shell is bought from China. It is in perfect stage, but no transmitter, the controller seems to be strange, I cannot figure out how to profit this control module so I decide to replace it with another DIY controller with TX. 
<img width="960" height="1280" alt="1797608047376_194587777588188069_121543298629946553_abfae439b44f4f592b2037a657dee7bf" src="https://github.com/user-attachments/assets/02215ee3-b3a5-461c-a93b-68772e029145" />   
Suite from my previous project which is a low-price and light-weight transmitter based on nRF24L01+, this time I aim to create a controller based on RX of this Tx. 
This is the schematics:
(1) The main MCU is Ch32M007E8R6, this is M (Motor) series from CH32, which is dotted pre-driver, so it can control directly up-to 6 MOSFET (3N + 3P) without minimum extra components
<img width="1030" height="437" alt="image" src="https://github.com/user-attachments/assets/a651d3a7-ea40-4ee9-a8cb-9957f09281a2" />   
(2) The schematic of motor controller is quite simple thank to MCU CH32M007   
<img width="709" height="607" alt="image" src="https://github.com/user-attachments/assets/79cb1bda-6816-4993-abd8-867c58a48b1b" />


The hardest resides on coding, to fully control CH32, we need to use MounRiver Studio, which in my opinion, is another Eclipse-based tool, but It's really fast, even more than the original Eclipse.
<img width="1917" height="1041" alt="image" src="https://github.com/user-attachments/assets/93e231d7-f048-47d5-a189-df4408174c3c" />
It will be familiar for the ones who are familiar with Eclipse.    

To add external libraryies, declare the path to these libraries in "Properties" of the project, tab "Include"
<img width="1253" height="756" alt="image" src="https://github.com/user-attachments/assets/1c0be6aa-ecd2-4b9e-9c56-be198d3a533f" />

One thing NOT TO FORGET: To change from C project to C++ project:   
(1) Look into the Toolbar -> Project -> Switch Project type (C/C++)   
(2) Change main.c --> main.cpp, and other libraries must also have ".hpp" and ".cpp" extension
