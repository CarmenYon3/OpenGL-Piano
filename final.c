/*
 *  Final Project - Fender Rhodes
 *
 *  A playable keyboard modeled after the fender rhodes
 *  Much of this project is based off of ex21
 *
 *  Key bindings :
 *  arrows     Change view angle
 *  PgDn/PgUp  Zoom in and out
 *  0          Reset view angle
 *  a - k      White keys
 *  w,e,t,y,u  Black keys
 *  m,n        Increase / Decrease octave
 *  ESC        Exit
 */
#include "CSCIx229.h"
#include "rhodes.h"

//Many of these values are artificacts from using ex21 as a starting point. 

int axes=0;       //  Display axes
int mode=1;       //  Projection mode
int side=0;       //  Two sided mode
int ntex=1;       //  Texture mode
int th=90,ph=15;    //  View angles
int Th=0,Ph=30;   //  Light angles
float sco=180;    //  Spot cutoff angle
float Exp=0;      //  Spot exponent
int at0=100;      //  Constant  attenuation %
int at1=0;        //  Linear    attenuation %
int at2=0;        //  Quadratic attenuation %
int fov=53;       //  Field of view (for perspective)
int light=1;      //  Lighting
double asp=1;     //  Aspect ratio
double dim=8;     //  Size of world
// Light values
int num       =   1;  // Number of quads
int inf       =   0;  // Infinite distance light
int smooth    =   1;  // Smooth/Flat shading
int local     =   0;  // Local Viewer Model
int emission  =   0;  // Emission intensity (%)
int ambient   =   15;  // Ambient intensity (%)
int diffuse   = 70;  // Diffuse intensity (%)
int specular  =   20;  // Specular intensity (%)
int shininess =   2;  // Shininess (power of two)
float X       = 0;    // Light X position
float Y       = 8;    // Light Y position
float Z       = 0;    // Light Z position
unsigned int textures[10];

//Keyboard Values
int octave = 3; //current octave being played
int whiteKeyDown[8] = {0,0,0,0,0,0,0,0}; //tracks white key presses
int blackKeyDown[8] = {0,0,0,0,0,0,0,0}; //tracks black key presses

/*
 *  SDL calls this routine to display the scene
 */
void display()
{
   rhodes(mode,side,ntex,axes,light,
     th,ph,dim,Th,Ph,X,Y,Z,
     emission,ambient,diffuse,specular,shininess,
     sco,Exp,at0,at1,at2,
     num,inf,smooth,local,octave,whiteKeyDown,blackKeyDown,textures);
   SDL_GL_SwapBuffers();
}

/*
 *  Call this routine when a key is pressed
 *     Returns 1 to continue, 0 to exit
 *  Partially reused from ex21
 */
int key(Mix_Chunk* samples[])
{
   const Uint8* keys = SDL_GetKeyState(NULL);
   //int shift = SDL_GetModState()&KMOD_SHIFT;

   //  Exit on ESC
   if (keys[SDLK_ESCAPE])
      return 0;
   else if (keys[SDLK_p])
      mode = 1-mode;
   //  Increase/decrease asimuth
   else if (keys[SDLK_RIGHT])
      th += 10;
   else if (keys[SDLK_LEFT])
      th -= 10;
   //  Increase/decrease elevation
   else if (keys[SDLK_UP])
      ph += 10;
   else if (keys[SDLK_DOWN])
      ph -= 10;
   //  PageUp key - increase dim
   else if (keys[SDLK_PAGEDOWN])
      dim += 0.2;
   //  PageDown key - decrease dim
   else if (keys[SDLK_PAGEUP] && dim>1)
      dim -= 0.2;
   else{
      if(octave < 5 && keys[SDLK_m]) octave++;//increases octave being played
      if(octave > 0 && keys[SDLK_n]) octave--;//decraces octave being played
         
      //white keys
      if (keys[SDLK_a]){ Mix_PlayChannel(-1,samples[(octave * 12) + 0],0); whiteKeyDown[0] = -1;}
      if (keys[SDLK_s]){ Mix_PlayChannel(-1,samples[(octave * 12) +2],0); whiteKeyDown[1] = -1;}
      if (keys[SDLK_d]){ Mix_PlayChannel(-1,samples[(octave * 12) +4],0); whiteKeyDown[2] = -1;}
      if (keys[SDLK_f]){ Mix_PlayChannel(-1,samples[(octave * 12) +5],0); whiteKeyDown[3] = -1;}
      if (keys[SDLK_g]){ Mix_PlayChannel(-1,samples[(octave * 12) +7],0); whiteKeyDown[4] = -1;}
      if (keys[SDLK_h]){ Mix_PlayChannel(-1,samples[(octave * 12) +9],0); whiteKeyDown[5] = -1;}
      if (keys[SDLK_j]){ Mix_PlayChannel(-1,samples[(octave * 12) +11],0); whiteKeyDown[6] = -1;}
      if (keys[SDLK_k] && octave != 4){ Mix_PlayChannel(-1,samples[(octave * 12) +12],0); whiteKeyDown[7] = -1;}

      //black keys
      if (keys[SDLK_w]){ Mix_PlayChannel(-1,samples[(octave * 12) +1],0); blackKeyDown[1] = -1;}
      if (keys[SDLK_e]){ Mix_PlayChannel(-1,samples[(octave * 12) +3],0); blackKeyDown[2] = -1;}
      if (keys[SDLK_t]){ Mix_PlayChannel(-1,samples[(octave * 12) +6],0); blackKeyDown[4] = -1;}
      if (keys[SDLK_y]){ Mix_PlayChannel(-1,samples[(octave * 12) +8],0); blackKeyDown[5] = -1;}
      if (keys[SDLK_u]){ Mix_PlayChannel(-1,samples[(octave * 12) +10],0); blackKeyDown[6] = -1;}
   }

   //  Wrap angles
   Th %= 360;
   Ph %= 360;
   th %= 360;
   ph %= 360;
   //  Update projection
   Project(mode?fov:0,asp,dim);
   //  Return 1 to keep running
   return 1;
}

/*
 *  Call this routine when the window is resized
 *  Reused from ex21
 */
void reshape(int width,int height)
{
   //  Ratio of the width to the height of the window
   asp = (height>0) ? (double)width/height : 1;
   //  Set the viewport to the entire window
   glViewport(0,0, RES*width,RES*height);
   //  Set projection
   Project(mode?fov:0,asp,dim);
}

/*
 *  Start up SDL and tell it what to do
 *  Reused and modified from ex21
 */
int main(int argc,char* argv[])
{
   int run=1;
   double t0=0;

   //  Initialize SDL
   SDL_Init(SDL_INIT_VIDEO);
   //  Set size, resizable and double buffering
   SDL_Surface* screen = SDL_SetVideoMode(1000,600,0,SDL_OPENGL|SDL_RESIZABLE|SDL_DOUBLEBUF);
   if (!screen) Fatal("Cannot set SDL video mode\n");
#ifdef USEGLEW
   //  Initialize GLEW
   if (glewInit()!=GLEW_OK) Fatal("Error initializing GLEW\n");
#endif
   //  Set window and icon labels
   SDL_WM_SetCaption("Michael Yon - Final Project","CMY");
   //  Set screen size
   reshape(screen->w,screen->h);

   //  Load textures
   textures[0] = LoadTexBMP("floor.bmp");
   textures[1] = LoadTexBMP("wall.bmp");
   textures[2] = LoadTexBMP("leather.bmp");
   textures[3] = LoadTexBMP("ribbedMetal.bmp");
   textures[4] = LoadTexBMP("fender.bmp");
   textures[5] = LoadTexBMP("panel.bmp");
   textures[6] = LoadTexBMP("carpet.bmp");
   textures[7] = LoadTexBMP("door.bmp");
   textures[8] = LoadTexBMP("jack.bmp");
   textures[9] = LoadTexBMP("ray.bmp");

   //  Initialize audio
   if (Mix_OpenAudio(44100,AUDIO_S16SYS,2,4096)) Fatal("Cannot initialize audio\n");
   //  Load boing

   Mix_Chunk* samples[60];
   // char* fileName;
   // for(int sample = 0; sample < 2; sample++){
   //       fileName = "";
   //       sprintf(fileName, "samples/Slice %d.wav",sample +1);
   //       samples[sample] = Mix_LoadWAV(fileName);
   //       if (!samples[sample]) Fatal("Cannot load\n");
   //    }

   //load sounds (could not get this to work in a loop :( )
   samples[0] = Mix_LoadWAV("samples/Slice 1.wav");
   samples[1] = Mix_LoadWAV("samples/Slice 2.wav");
   samples[2] = Mix_LoadWAV("samples/Slice 3.wav");
   samples[3] = Mix_LoadWAV("samples/Slice 4.wav");
   samples[4] = Mix_LoadWAV("samples/Slice 5.wav");
   samples[5] = Mix_LoadWAV("samples/Slice 6.wav");
   samples[6] = Mix_LoadWAV("samples/Slice 7.wav");
   samples[7] = Mix_LoadWAV("samples/Slice 8.wav");
   samples[8] = Mix_LoadWAV("samples/Slice 9.wav");
   samples[9] = Mix_LoadWAV("samples/Slice 10.wav");
   samples[10] = Mix_LoadWAV("samples/Slice 11.wav");
   samples[11] = Mix_LoadWAV("samples/Slice 12.wav");
   samples[12] = Mix_LoadWAV("samples/Slice 13.wav");
   samples[13] = Mix_LoadWAV("samples/Slice 14.wav");
   samples[14] = Mix_LoadWAV("samples/Slice 15.wav");
   samples[15] = Mix_LoadWAV("samples/Slice 16.wav");
   samples[16] = Mix_LoadWAV("samples/Slice 17.wav");
   samples[17] = Mix_LoadWAV("samples/Slice 18.wav");
   samples[18] = Mix_LoadWAV("samples/Slice 19.wav");
   samples[19] = Mix_LoadWAV("samples/Slice 20.wav");
   samples[20] = Mix_LoadWAV("samples/Slice 21.wav");
   samples[21] = Mix_LoadWAV("samples/Slice 22.wav");
   samples[22] = Mix_LoadWAV("samples/Slice 23.wav");
   samples[23] = Mix_LoadWAV("samples/Slice 24.wav");
   samples[24] = Mix_LoadWAV("samples/Slice 25.wav");
   samples[25] = Mix_LoadWAV("samples/Slice 26.wav");
   samples[26] = Mix_LoadWAV("samples/Slice 27.wav");
   samples[27] = Mix_LoadWAV("samples/Slice 28.wav");
   samples[28] = Mix_LoadWAV("samples/Slice 29.wav");
   samples[29] = Mix_LoadWAV("samples/Slice 30.wav");
   samples[30] = Mix_LoadWAV("samples/Slice 31.wav");
   samples[31] = Mix_LoadWAV("samples/Slice 32.wav");
   samples[32] = Mix_LoadWAV("samples/Slice 33.wav");
   samples[33] = Mix_LoadWAV("samples/Slice 34.wav");
   samples[34] = Mix_LoadWAV("samples/Slice 35.wav");
   samples[35] = Mix_LoadWAV("samples/Slice 36.wav");
   samples[36] = Mix_LoadWAV("samples/Slice 37.wav");
   samples[37] = Mix_LoadWAV("samples/Slice 38.wav");
   samples[38] = Mix_LoadWAV("samples/Slice 39.wav");
   samples[39] = Mix_LoadWAV("samples/Slice 40.wav");
   samples[40] = Mix_LoadWAV("samples/Slice 41.wav");
   samples[41] = Mix_LoadWAV("samples/Slice 42.wav");
   samples[42] = Mix_LoadWAV("samples/Slice 43.wav");
   samples[43] = Mix_LoadWAV("samples/Slice 44.wav");
   samples[44] = Mix_LoadWAV("samples/Slice 45.wav");
   samples[45] = Mix_LoadWAV("samples/Slice 46.wav");
   samples[46] = Mix_LoadWAV("samples/Slice 47.wav");
   samples[47] = Mix_LoadWAV("samples/Slice 48.wav");
   samples[48] = Mix_LoadWAV("samples/Slice 49.wav");
   samples[49] = Mix_LoadWAV("samples/Slice 50.wav");
   samples[50] = Mix_LoadWAV("samples/Slice 51.wav");
   samples[51] = Mix_LoadWAV("samples/Slice 52.wav");
   samples[52] = Mix_LoadWAV("samples/Slice 53.wav");
   samples[53] = Mix_LoadWAV("samples/Slice 54.wav");
   samples[54] = Mix_LoadWAV("samples/Slice 55.wav");
   samples[55] = Mix_LoadWAV("samples/Slice 56.wav");
   samples[56] = Mix_LoadWAV("samples/Slice 57.wav");
   samples[57] = Mix_LoadWAV("samples/Slice 58.wav");
   samples[58] = Mix_LoadWAV("samples/Slice 59.wav");
   samples[59] = Mix_LoadWAV("samples/Slice 60.wav");
   //throw fatal exception if samples cannot load
   for(int i = 0; i < 60; i++)
      if (!samples[i]) Fatal("Cannot load\n");
   
   //  SDL event loop
   ErrCheck("init");
   while (run)
   {
      //  Elapsed time in seconds
      double t = SDL_GetTicks()/1000.0;
      //  Process all pending events
      SDL_Event event;
      while (SDL_PollEvent(&event))
         switch (event.type)
         {
            case SDL_VIDEORESIZE:
               screen = SDL_SetVideoMode(event.resize.w,event.resize.h,0,SDL_OPENGL|SDL_RESIZABLE|SDL_DOUBLEBUF);
               reshape(screen->w,screen->h);
               break;
            case SDL_QUIT:
               run = 0;
               break;
            case SDL_KEYDOWN:
               run = key(samples);
               t0 = t+0.3;  // Wait 1/2 s before repeating
               break;
            default:
               //  Do nothing
               break;
         }
      //  if key is held for long enough, end animation
      if (t-t0>0.05)
      {
         for(int i = 0; i < 8; i++){
            whiteKeyDown[i] = 0;
            blackKeyDown[i] = 0;
         }
      }
      //  Display
      Th = fmod(90*t,360.0);
      display();
      //  Slow down display rate to about 100 fps by sleeping 5ms
      SDL_Delay(5);
   }
   //  Shut down SDL
   Mix_CloseAudio();
   SDL_Quit();
   return 0;
}
