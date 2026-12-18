# RC-cano
The cano shell is bought from China. It is in perfect stage, but no transmitter, the controller seems to be strange, I cannot figure out how to profit this control module so I decide to replace it with another DIY controller with TX. 
<img width="960" height="1280" alt="1797608047376_194587777588188069_121543298629946553_abfae439b44f4f592b2037a657dee7bf" src="https://github.com/user-attachments/assets/02215ee3-b3a5-461c-a93b-68772e029145" />   
Suite from my previous project which is a low-price and light-weight transmitter based on nRF24L01+, this time I aim to create a controller based on RX of this Tx. 
This is the schematics:
(1) The main MCU is Ch32M007E8R6, this is M (Motor) series from CH32, which is dotted pre-driver, so it can control directly up-to 6 MOSFET (3N + 3P) without minimum extra components
<img width="1030" height="437" alt="image" src="https://github.com/user-attachments/assets/a651d3a7-ea40-4ee9-a8cb-9957f09281a2" />   
(2) The schematic of motor controller is quite simple thank to MCU CH32M007   
<img width="709" height="607" alt="image" src="https://github.com/user-attachments/assets/79cb1bda-6816-4993-abd8-867c58a48b1b" />


