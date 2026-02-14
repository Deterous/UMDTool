# UMDTool
_One Tool to **Dump** them all. One Tool to **Support** them all and **Preserve** them for everyone._
<br />

Unlike all previous dumping tools this one approaches the UMD on a lower level. The biggest of shout-outs to Zecoxao for pushing things and Mr John Doe himself for his time and work making it finally possible to dump everything more or less in one go.

<table><tr>
<td><img src="https://github.com/Freakler/UMDTool/blob/master/pic/umdtool_000.png"></td>
<td><img src="https://github.com/Freakler/UMDTool/blob/master/pic/umdtool_002.png" width="235"><br>
<img src="https://github.com/Freakler/UMDTool/blob/master/pic/umdtool_003.png" width="235"></td>
</tr></table>
<br />
With UMDTool it is now possible to dump WHATEVER disc from Homebrew-mode including movies AND their previously undumpable update partition! Other tools as well as USB-dumping is still totally fine to use _(when supporting the disc of course)_ and should create the same hashes / backups!
> [!NOTE]
> - Games will be dumped to **ms0:/ISO** and Media discs to **ms0:/ISO/VIDEO** automatically
> - For dumping region locked UMDs please use the fake-region feature _(for now)_
<br />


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

### Media/Device Key Index
Each UMD has a small special area where keys necessary for decryption of the discs contents are located.. this is the **"Media Key Index"**. When a UMD is inserted into the PSP System this is one of the first things that is checked in the read process of the disc.

<img src="https://github.com/Freakler/UMDTool/blob/master/pic/mki.png">

On the PSP a similar Index exists inside the IDStorage, this is the **"Device Key Index"** which is unique for different region systems. 
Both Indexes will be compared against each other and in case the same Identifier is found in both, the system uses both keys for the decryption process of the discs actual data.
When there is no match the data simply can't be decrypted properly and the system returns an unknown region / disc could not be read error. 

And this is how region locking works on the PlayStation Portable! In the example above the Game is usable all over the world while the Movie & Audio is region locked to North America

|Code |     |Region                  | Model    |
|-----|-----|------------------------|----------|
| 0xF | W   | "World"                |          |
| 0x0 | J1  | Japan                  | PSP-X000 |
| 0x1 | UC2 | North America          | PSP-X001 |
| 0x2 | CEL | Europe                 | PSP-X004 |
| 0x3 | KR2 | Korea                  | PSP-X005 |
| 0x4 | CEK | United Kingdom         | PSP-X003 |
| 0x5 | MX2 | Latin America / Mexico | PSP-X010 |
| 0x6 | AU3 | Australia & NewZealand | PSP-X002 |
| 0x7 | E12 | Hong Kong              | PSP-X006 |
| 0x8 | TW1 | Taiwan                 | PSP-X007 |
| 0x9 | RU3 | Russia                 | PSP-X008 |
| 0xA | CN9 | China                  | PSP-X009 |

<br /><br />

## Installation
Copy the ```UMDTool``` folder into your ```/PSP/GAME/``` directory. 
<br />
> [!NOTE]
> A CustomFirmware based on 6.60 / 6.61 like [ARK-4](https://github.com/PSP-Archive/ARK-4) is required. _(for now)_

<br /> 

## To-Do List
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
- **martepato** for testing <br>
- **koutsie** for testing <br>