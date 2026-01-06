#UMDTool
One Tool to **Dump** them all. One Tool to **Support** them all and **Preserve** them for everyone.
![ref0](https://github.com/Freakler/UMDtool/blob/main/pic/umdtool_000.png)
![ref0](https://github.com/Freakler/UMDtool/blob/main/pic/umdtool_001.png)
![ref0](https://github.com/Freakler/UMDtool/blob/main/pic/umdtool_002.png)
![ref0](https://github.com/Freakler/UMDtool/blob/main/pic/umdtool_003.png)

Unlike all previous dumping tools this one approaches the UMD on a lower level. The biggest of shout-outs to Zecoxao and Mr John Doe himself for his time and work makeing it finally possible to dump everything more or less in one go.

Games will be dumped to **ms0:/ISO** and Media discs to **ms0:/ISO/VIDEO**

A custom firmware based on 6.60 / 6.61 like ARK-4 is required. (for now)


### Some UMD trivia
A UMD can be seperated into multiple parts which we historically refer to as the "Game-" and "Media partition". While its not technically a partition there are basically two ISO9660 images where either one is loaded, decrypted and usable at a time.
The most prominent example can be seen with Movies where a firmware update is also present on the disc. Here the update files are located on the first partition while the actual movie data is found on a second one.
Since firmware updates are technically games and are loaded in a special way, they probably need to be on the Game partition to work. Which also means games and updates files are always on the same partition.

![ref0](https://github.com/Freakler/UMDtool/blob/main/pic/view.png)

Why are there empty null-byte files inside the dumps on these special multi-partition discs? 
This has to do with how things are displayed in the VSH. The PSP needs ICON0.PNG, PIC1.PNG etc but most importantly the PARAM.SFO file which holds all info needed. 
Now the Media partition is loaded inside the VSH which is also why you can HOME-out, navigate the XMB and return to your movie for example. 
In this instance it also needs to know the details about the update which is located on the inactive other partition. So there simply is a copy of the XMB assets like the PNGs and the PARAM.SFO! Everything else is either not present or empty.
Then once you start the Game or Update from XMB it loads the other partition. 


## Installation
Copy the ```UMDTool``` folder into the ```/PSP/GAME/``` directory. 


## Todolist
- sign for OFW support
- allow any region disc being dumped
- eliminate the need to manually open/close the drive for swapping 
- Japanese target filename support
- figure out why VLF behaves differently on different Firmwares


## Thanks & Greetings
Zer0Tolerance for research
zecoxao for pushing things
Krazynez for samples
Acid_Snake for libpspexploit
raing3 for PSPTool
Dark_AleX for vlf lib
Yoti for code
The_FloW for code
UMDatabase for samples
crozone for testing