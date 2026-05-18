# Take Home Test
This repository is the submission for my Take home test for Mayhem Games.  
Note: Required Plugin- Update Rate Optimisation Blueprint Nodes.  
https://www.fab.com/listings/67102b1e-b955-4ad3-927e-240b4c2b8101

## Controls
 
| Gamepad  | Keyboard | Description |
| -------- | -------- | ----------- |
| Left Joystick   | WASD   | Character Movement |
| Right Joystick  | Mouse   | Camera Rotation |
| GamePad Face button Dow   | Space Bar   | Jump |
| D-Pad Up   | E   | Equip/Unequip weapon |
| D-Pad Left   | H   | Head Swap |
| D-Pad Down   | T   | Torso Swap  |
| D-Pad Right  | L   | Legs Swap |
| Left trigger   | Right Mouse Click   | Aim |

## Introduction 
The character movement has 2 modes, Free move and strafe. The strafe animations only play when the character is armed and aiming, otherwise it works as a free look and the character faces the moving direction.

## Character and Anim BP
The Locomotion is a simple setup. The construction script contains the Set Leader Pose component with arms as the Leader Bone component. (More on that later)  
<img width="696" height="417" alt="Untitled" src="https://github.com/user-attachments/assets/6363ced5-c9dc-4370-878c-2c2c748c06fe" />

At the Event begin, it spawns the weapon and also casts to the Anim BP, in this case it only is used to get the status of the variable is Armed. It has your basic Enhanced inputs and the corresponding logic to control the variables associated with that logic.  
It also has the swap logic housed inside.
<img width="1168" height="1117" alt="Swap logic" src="https://github.com/user-attachments/assets/67661956-69ac-4d9d-8acf-485adb382825" />  
The anim BP is using the custom class, called "My Anim Insatnce" with the 4 variables exposed (Speed, Direction, bIsFalling, FVector Velocity). Havent used property acces that much since all the other values comes from the 4 values.  

### Anim BP
The Initialize event is casting to the characte and saving the reference for it along with the character movement reference.(This is mainly used to get values for the actor and controller rotation for aim angle calculation)  The variable setting is done through Native Thread SafeUpdate Animation event. There are 2 funtions, one for movement values(Some of these variables are not beiong used in the final project. But I kept it in just in case), and the other for Weapon and Aim state values. Both of which are threadsafe.  
I used stride warping because in my experience it has the best performace to quality ratio. There is no feet sliding as well. Since it was just once character it worked fine. But for larger crowds Distance matching seems to be the best option. Since Stride warping would have issues when there are multiple characters in game. Motion matching gives the best results but for mobile its out of the question entirely, since its computaionally very heavy.
I haven't used FAnimInstanceProxy, and in all honesty it's because I had already set it up in the Anim Instance and by the time I had realised it, it would have taken some time to shift it. But it would have taken care of thread safety and also boosted performance, since its a safe place to do animation work off the game thread.  

### Aim Layer
The Aim Layer is a 1D Blend Space for Pitch. Its using Up, Down and Forward Aim pose to blend between the three. For Yaw I am using the Spine bone rotation to calculate it. I used float values instead of a curve since I personally find it better to work with values than curves (I swwear I am not weird). In the Branch Filter the Bone name is set to spine_01 as mentioned in the Test, the legs are untouched. Its using a bool to turn the layer on and off. The Aim and weapon animation works fine, the only exception being the uneqip animation, its a bit unpolished and I couldn't make it the best I could given the time constraints.  

### IK
The IK setup is a standard one. Have used 2 bone IK to set it up. Its a simple trace and check logic to check how far the feet should be and then adjusting the pelvis according to the feet that is lower' position. The foot doesnt rotate itself on slopes since it would require additional bone and trace check which is not ideal for performace on mobile. Its getting switched using the "InAir" Variable and turns on and off without a hitch.  

### FX Socket
The Niagara effect is a basic one, just red sparks. Instead of placing the FX Notifies manually I had made an anim modifier BP to Set it at the same position as the L and R Contact points but in a seperate notify track. And then i am applied it on to all the animations. Its better this way since there is gonna be a lots of more animations. For the naming I believe its best not to overthink it and just go with the simplest one, since it saves time in reading what the animation or socket in this case is doing. This is the naming convention I would suggest-  

{bone_region} _ {side} _ socket _ {type}  

In this case foot_l_socket_spark would work. It Also works in case of quadrapeds, e.g.- for the front right socket its gonna be- "foot_fr_socket_vfx".  

## Modular Character
For modular character I went with Leader Pose Component. I have 3 meshes 1 Manny and 2 Quinn. Due to time constarinmts I used 2 quinn models with different materials. Also you may notice that quinn's nech doesn align, this again could be improves with better Modelling approach but I just worked with what I had and polish was out of scope.  

Yes, the Leader Pose Component has a higher Render thread cost than skeletal Mesh Merge but I believe Leader Pose would be a good balance between performance, anim budget (since it used the same animation as leader so no extra anim compute) and production times. Since its much faster to set up than Skeletal Mesh Pose, and the Mobile BR in question is a live service game, the production time is a bug factor. An argument can be made for Skeletal Mesh Merge as well if the Production time not a factor.  
This option is scalable since the anim cost is low because the modular component just copy the anims from the leader. and since the skeleton is same there is no additional anim compute cost.  

 

## Additional Topic
- For Performance I used Thread safe function in Anim BP and also used Proprty access (although sparingly), instad of calling variabls directly. I also used URO plugin to optimise the update rate for non rendered meshes amoung other things
<img width="2053" height="355" alt="URO" src="https://github.com/user-attachments/assets/4405227f-3e8a-4bae-9be9-a927fd501dfd" />
- The Anim BP is thread safe and the nodes in anim graph are Fast pathed.
- For retargetting I would set up the IK retagetter and use the retarget pose from mesh node in the Anim BP.
- The first thing I would change for the character controller is improving the optimisation bit and give more time to variable and values handling. I really think that I can improve on that part. Handling the Aiming poses can also be improved, instead of 1D blend space I could use have used 2D blend spaces with proper poses, that would have also solved the issue with the extreme angles edge cases that was mentioned in the first round of interview. Honestly I have used all the knowledge I had and some more about optimization into this test. This really shows that how much optimised Mobile games need to be. I think everything else is seondary for me and optimistion and LOD (both mesh and Anim) handling is the first thing I would work on.

Fin.













