/*
 *  UMDTool
 *  Copyright (C) 2026, Freakler
 *  
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *  
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU General Public License for more details.
 *  
 *  You should have received a copy of the GNU General Public License
 *  along with this program. If not, see <http://www.gnu.org/licenses/>.
 */
 
#include <pspsdk.h>
#include <pspkernel.h>
#include <psppower.h>
#include <stdio.h>
#include <string.h>
#include <vlf.h>

#include "prx/intraFont_prx.h"
#include "prx/vlf_prx.h"
#include "prx/iop_prx.h"

#include "res/logo_png.h"
//#include "res/logo_part_png.h"
#include "res/icon_game_png.h"
#include "res/icon_video_png.h"
#include "res/icon_audio_png.h"
#include "res/game_icon0_png.h"
#include "res/video_icon0_png.h"
#include "res/audio_icon0_png.h"
#include "res/update_icon0_png.h"

extern int app_main(int argc, char *argv[]); // main.c


//int exited = 0;
//int suspended = 0;
char app_path[256] = "test";


int SetupCallbacks(void) {
   int CallbackThread(SceSize args, void *argp) {
      
      int exit_callback(int arg1, int arg2, void *common) {
         // exited = 1; // true
         sceKernelExitGame(); // handle here and just exit
         return 0;
      }
      
      int power_callback(int unknown, int pwrflags, void* args) {
         if (pwrflags & PSP_POWER_CB_POWER_SWITCH || pwrflags & PSP_POWER_CB_SUSPENDING) {
            //suspended = 1; // true
         }
         else if (pwrflags & PSP_POWER_CB_RESUMING) {
            
         }
         else if (pwrflags & PSP_POWER_CB_RESUME_COMPLETE) {
            //suspended = 0; // false
         }

         return 0;
      } 
      
      SceUID exitCallbackID = sceKernelCreateCallback("Exit Callback", exit_callback, NULL); // register
      sceKernelRegisterExitCallback(exitCallbackID);
      
      //SceUID powerCallbackID = sceKernelCreateCallback("Power Callback", power_callback, NULL); // register
      //scePowerRegisterCallback(0, powerCallbackID); 
   
      sceKernelSleepThreadCB(); // sleep and handle callbacks
      return 0;
   }

   int thid = sceKernelCreateThread("update_thread", CallbackThread, 0x11, 0xFA0, 0, 0);
   if(thid >= 0)
      sceKernelStartThread(thid, 0, 0);

   return thid;
}

void ExtractResource(char *path, char *buf, int size) {
   SceUID out, test;
   
   test = sceIoOpen(path, PSP_O_RDONLY, 0777);
   if( test >= 0 ) 
      sceIoClose(test); 
   
   else { // file does not exist
      out = sceIoOpen(path, PSP_O_WRONLY | PSP_O_CREAT, 0777);
      sceIoWrite(out, buf, size);
      sceIoClose(out);
   }
}

void LoadStartModuleBuffer(char *path, char *buf, int size, SceSize args, void *argp) {
   SceUID mod, out;

   sceIoRemove(path);
   
   out = sceIoOpen(path, PSP_O_WRONLY | PSP_O_CREAT, 0777);
   sceIoWrite(out, buf, size);
   sceIoClose(out);

   mod = sceKernelLoadModule(path, 0, NULL);
   mod = sceKernelStartModule(mod, args, argp, NULL, NULL);
   sceIoRemove(path);
}

int start_thread(SceSize args, void *argp) {
   char *path = (char *)argp;
   int last_trail = -1;
   int i;

   if (path) {
      for (i = 0; path[i]; i++) {
         app_path[i] = path[i]; // backup for later
         if (path[i] == '/')
            last_trail = i;
      }
   }

   if (last_trail >= 0) {
      path[last_trail] = 0;
      app_path[last_trail] = 0;
   }
   
   sceIoChdir(path);
   path[last_trail] = '/'; // repair

   
   sceIoMkdir("resources", 0777); // if not there yet
   
   ExtractResource("resources/logo.png", (void *)logo_png, logo_png_size);
   //ExtractResource("resources/logo_part.png", (void *)logo_part_png, logo_part_png_size);
   
   ExtractResource("resources/icon_game.png", (void *)icon_game_png, icon_game_png_size);
   ExtractResource("resources/icon_video.png", (void *)icon_video_png, icon_video_png_size);
   ExtractResource("resources/icon_audio.png", (void *)icon_audio_png, icon_audio_png_size);
   
   ExtractResource("resources/GAME_ICON0.PNG", (void *)GAME_ICON0_PNG, GAME_ICON0_PNG_size);
   ExtractResource("resources/VIDEO_ICON0.PNG", (void *)VIDEO_ICON0_PNG, VIDEO_ICON0_PNG_size);
   ExtractResource("resources/AUDIO_ICON0.PNG", (void *)AUDIO_ICON0_PNG, AUDIO_ICON0_PNG_size);
   ExtractResource("resources/UPDATE_ICON0.PNG", (void *)UPDATE_ICON0_PNG, UPDATE_ICON0_PNG_size);
   
   LoadStartModuleBuffer("iop.prx", (void *)iop_prx, iop_prx_size, args, argp);
   LoadStartModuleBuffer("intraFont.prx", (void *)intraFont_prx, intraFont_prx_size, args, argp);
   LoadStartModuleBuffer("vlf.prx", (void *)vlf_prx, vlf_prx_size, args, argp);
      
   vlfGuiInit(15000, app_main);
   
   return sceKernelExitDeleteThread(0);
}


int module_start(SceSize args, void *argp) {
   SetupCallbacks();
   
   SceUID thid = sceKernelCreateThread("start_thread", start_thread, 0x10, 0x4000, 0, NULL);
   if (thid < 0)
      return thid;

   sceKernelStartThread(thid, args, argp);
   
   return 0;
}

