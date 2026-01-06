# UMDTool
_One Tool to **Dump** them all. One Tool to **Support** them all and **Preserve** them for everyone._
<br />

Unlike all previous dumping tools this one approaches the UMD on a lower level. The biggest of shout-outs to Zecoxao for pushing things and Mr John Doe himself for his time and work making it finally possible to dump everything more or less in one go.

<img src="https://github.com/Freakler/UMDTool/blob/master/pic/umdtool_000.png"><br>
<img src="https://github.com/Freakler/UMDTool/blob/master/pic/umdtool_002.png" width="200">
<img src="https://github.com/Freakler/UMDTool/blob/master/pic/umdtool_001.png" width="200">
<img src="https://github.com/Freakler/UMDTool/blob/master/pic/umdtool_003.png" width="200">

Games will be dumped to **ms0:/ISO** and Media discs to **ms0:/ISO/VIDEO**
<br /><br />



### Some UMD trivia
A UMD can be seperated into multiple parts which we historically refer to as the _"Game-"_ and _"Media partition"_. While its not technically a partition there are basically two ISO9660 images where either one is loaded, decrypted and usable at a time.<br>
The most prominent example can be seen with Movies where a firmware update is also present on the disc. Here the update files are located on the first partition while the actual movie data is found on a second one.
Since firmware updates are technically games and are loaded in a special way, they probably need to be on the Game partition to work. Which also means games and updates files are always on the same partition.

<img src="https://github.com/Freakler/UMDTool/blob/master/pic/view.png">

> Why are there empty null-byte files inside the dumps on these special multi-partition discs?

This has to do with how things are displayed in the VSH. The PSP needs ICON0.PNG, PIC1.PNG etc but most importantly the PARAM.SFO file which holds all info needed. 
Now the Media partition is loaded inside the VSH which is also why you can HOME-out, navigate the XMB and return to your movie for example. 
In this instance it also needs to know the details about the update which is located on the inactive other not-loaded partition. So there simply is a copy of the XMB assets like the PNGs and the PARAM.SFO! Everything else is either not present or empty.
Then once you start the Game or Update from XMB it loads the other partition. 
<br><br>

## Installation
Copy the ```UMDTool``` folder into your ```/PSP/GAME/``` directory. 
<br />
> [!NOTE]
> A CustomFirmware based on 6.60 / 6.61 like [ARK-4](https://github.com/PSP-Archive/ARK-4) is required. _(for now)_

<br /> 

## Todolist
- sign for OFW support
- allow any region disc being dumped
- eliminate the need to manually open/close the drive for swapping 
- Japanese target filename support
- figure out why VLF behaves differently on different Firmwares
<br><br>

## Thanks & Greetings
- **Zer0Tolerance** for research <br>
- **zecoxao** for pushing things <br>
- **Krazynez** for samples <br>
- **Acid_Snake** for libpspexploit <br>
- **raing3** for PSPTool <br>
- **Dark_AleX** for vlf lib <br>
- **Yoti** for code <br>
- **The_FloW** for code <br>
- **UMDatabase** for samples <br>
- **crozone** for testing <br>

