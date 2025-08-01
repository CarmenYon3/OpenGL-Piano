/*
 * Draws the scene for the final project
 */
#include "CSCIx229.h"
#include "rhodes.h"

typedef struct {float x, y;} vec2;

//coordinates for a crosssection of a knob
vec2 knobCoords[] = {
      {5,0},
      {3,1},
      {2,5},
      {0,5}
   };

//coordinates for a crosssection of a foam panel piece
vec2 foamPanelCoords[] = {
   {0,0},
   {2,1},
   {0,2}
};

/*
 *  Draw vertex in polar coordinates with normal
 */
static void Vertex(double th,double ph)
{
   glVertex3d(Sin(th)*Cos(ph),Cos(th)*Cos(ph),Sin(ph));
}
/**
 * @brief Draws an extrusion of a 2d polygon given a set of coordinates
 * 
 * @param coordsXY coordinates array
 * @param coordsLength size of coordinates array
 * @param depth depth of extrusion
 * @param x x pos
 * @param y y pos
 * @param z z pos
 */
void drawExtrusion(int coordsXY[],int coordsLength,float depth,float x, float y, float z){
   glPushMatrix();

   glTranslated(x,y,z);

   float texScale = 4;

   //right side
   glNormal3f(0,0,1);
   glBegin(GL_QUAD_STRIP);
      for(int i = 0; i < coordsLength/2; i += 2){
         glTexCoord2f((coordsXY[i] + 100 )/ texScale ,(coordsXY[i+1] + 100) / texScale); glVertex3f(coordsXY[i],coordsXY[i+1],depth);
         glTexCoord2f( (coordsXY[coordsLength -2 - i] + 100 ) / texScale,(coordsXY[coordsLength - 1 -i] + 100)/ texScale); glVertex3f(coordsXY[coordsLength -2 - i],coordsXY[coordsLength - 1 -i],depth);
      }
   glEnd();

   //left side
   glNormal3f(0,0,-1);
   glBegin(GL_QUAD_STRIP);
      for(int i = 0; i < coordsLength/2; i += 2){
         glTexCoord2f((coordsXY[i] + 100 )/ texScale ,(coordsXY[i+1] + 100) / texScale); glVertex3f(coordsXY[i],coordsXY[i+1],-depth);
         glTexCoord2f( (coordsXY[coordsLength -2 - i] + 100 ) / texScale,(coordsXY[coordsLength - 1 -i] + 100)/ texScale); glVertex3f(coordsXY[coordsLength -2 - i],coordsXY[coordsLength - 1 -i],-depth);
      }
   glEnd();

   //top
   glBegin(GL_QUADS);
      for(int i = 0; i <= coordsLength-2; i += 2){
         float dx = coordsXY[i % coordsLength] - coordsXY[(i+2) % coordsLength];
         float dy = coordsXY[(i+1) % coordsLength] - coordsXY[(i+3) % coordsLength];

         glNormal3f(-dy,dx,0);

         glTexCoord2f(0,0); glVertex3f(coordsXY[i % coordsLength],coordsXY[(i+1) % coordsLength],-depth);
         glTexCoord2f(0,2*depth / texScale); glVertex3f(coordsXY[i % coordsLength],coordsXY[(i+1) % coordsLength],depth);
         glTexCoord2f(sqrt((dx * dx) + (dy * dy)) / texScale ,2*depth / texScale); glVertex3f(coordsXY[(i+2) % coordsLength],coordsXY[(i+3) % coordsLength],depth);
         glTexCoord2f(sqrt((dx * dx) + (dy * dy))/ texScale,0) ; glVertex3f(coordsXY[(i+2) % coordsLength],coordsXY[(i+3) % coordsLength],-depth);
      }

   glEnd();

   glPopMatrix();

}

/**
 * @brief Draws a single white key
 * 
 * @param y y location
 * @param z z location
 */
void drawWhiteKey(float z, float y){
   glPushMatrix();

   //set color, scale, and position of key
   glColor3f(1,1,1);
   glRotatef(-3*y,0,0,1);
   glTranslated(-7,0,z);
   glScaled( 0.3, 0.3,0.3);

   //draw the key
   int whiteKeyCoordsLen = 8;
   int whiteKeyCoords[] = {
      9,3,
      -9,3,
      -9,0,
      0,0
   };
   drawExtrusion(whiteKeyCoords,whiteKeyCoordsLen,1.5,0,0,0);

   glPopMatrix();
}

/**
 * @brief Draws a single black key
 * 
 * @param z z location
 * @param y y location
 */
void drawBlackKey(float z,float y){
   glPushMatrix();

   //sets color, scale and position of key
   glColor3f(0.1,0.1,0.1);
   glRotatef(-2*y,0,0,1);
   glTranslated(-7,0,z);
   glScaled( 0.3, 0.3,0.3);

   //draws black key using coordinates
   int blackKeyCoordsLen = 8;
   int blackKeyCoords[] = {
      9,4,
      -1,4,
      -2,2,
      9,2
   };
   drawExtrusion(blackKeyCoords,blackKeyCoordsLen,1,0,0,0);

   glPopMatrix();
}
/**
 * @brief Draws a knob
 * 
 * @param x x position 
 * @param y y position
 * @param z z position
 * @param th rotate about z axis
 */
void drawKnob(float x, float y, float z, int th){
   glPushMatrix();

   //Translate and rotate given parameters
   glTranslated(x,y,z);
   glRotatef(th,0.0,0,1.0);
   glScaled(0.15,0.15,0.15);

   glColor3f(0.2,0.2,0.2);
   
   //draw sides
   for(int i = 0; i < 2; i++){
      glBegin(GL_QUAD_STRIP);
      for(int th = 0; th <= 360; th += 15){
         int dx = knobCoords[i+1].x - knobCoords[i].x;
         int dy = knobCoords[i+1].y - knobCoords[i].y;
         glNormal3f(Cos(th)*dy,-dx,Sin(th)*dy);
         glVertex3f(Cos(th)*knobCoords[i].x, knobCoords[i].y,Sin(th)*knobCoords[i].x);
         glVertex3f(Cos(th)*knobCoords[i+1].x, knobCoords[i+1].y,Sin(th)*knobCoords[i+1].x);
      }
      glEnd();
   }
   glColor3f(0.7,0.7,0.7);

   //draw top
   glBegin(GL_TRIANGLE_FAN);
      glNormal3f(0,1,0);
      glVertex3f(knobCoords[3].x, knobCoords[3].y,knobCoords[3].x);
      for(int th = 0; th <= 360; th += 15){
         glVertex3f(Cos(th)*knobCoords[2].x, knobCoords[2].y,Sin(th)*knobCoords[2].x);
      }
   glEnd();

   glPopMatrix();
}

void drawLeg(int length, int x, int y, int z, int rz, int rx){

   glPushMatrix();

   //Translate and rotate given parameters
   glTranslated(x,y,z);
   glRotatef(rz,0.0,0,1.0);
   glRotatef(rx,1.0,0,0.0);

   //width of the leg
   float wid = 0.4;

   //draw the leg
   glBegin(GL_QUAD_STRIP); 
   for(int th = 0; th <= 360; th += 30){
      glNormal3f(Cos(th),0,Sin(th));
      glVertex3f(wid * Cos(th),0,wid * Sin(th));
      glVertex3f(wid * Cos(th),-length,wid * Sin(th));
   }
   glEnd();

   glPopMatrix();
}

void drawFenderRhodes(int octave, int whiteKeyDown[],int blackKeyDown[], unsigned int textures[]){
   glPushMatrix();
   //set scale of the keyboard
   glScaled(0.2,0.2,0.2);

   //modulates leather texture a tad darker
   glColor3f(0.8,0.8,0.8);

   //enable textures, bind leather texture, and set shinyness
   glEnable(GL_TEXTURE_2D);
   glTexEnvi(GL_TEXTURE_ENV , GL_TEXTURE_ENV_MODE , GL_MODULATE);
   glBindTexture(GL_TEXTURE_2D,textures[2]); 
   glMaterialf(GL_FRONT,GL_SHININESS,pow(2.0,5));

   //draw sides of the case using coords
   int sideDepth = 1;
   int sideCoords[] = { 
      11,5, //0,1
      10,5, //2,3
      -10,0, //4,5
      -11,0, //6,7
      -11,-2, //8,9
      -10,-2, //10,11
      10,-2, //12,13
      11,-2 //14,15
   };
   int sideCoordsLen = 16;
   drawExtrusion(sideCoords,sideCoordsLen,sideDepth,0,0,29);
   drawExtrusion(sideCoords,sideCoordsLen,sideDepth,0,0,-29);

   //draw back of case using coords
   int backDepth = 28;
   int backCoords[] = { 
      11,5, 
      10,5, 
      10,-2,
      11,-2 
   };
   int backCoordsLen = 8;
   drawExtrusion(backCoords,backCoordsLen,backDepth,0,0,0);

   //draw bottom using coords
   int bottomDepth = 28;
   int bottomCoords[] = { 
      11,0,
      -11,0,
      -11,-2,
      11,-2
   };
   int bottomCoordsLen = 8;
   drawExtrusion(bottomCoords,bottomCoordsLen,bottomDepth,0,0,0);

   glDisable(GL_TEXTURE_2D);

   
   //change color for main body
   glColor3f(0.1,0.1,0.1);
   //draw main body using coords
   int bodyDepth = 28;
   int bodyCoords[] = {
      10,5,
      10,6,
      -3,6,
      -5,0
   };
   int bodyCoordsLen = 8;
   drawExtrusion(bodyCoords,bodyCoordsLen,bodyDepth,0,0,0);

   //Draw Foot pedal using coords
   int pedalHousingLen = 10;
   int pedalHousingCoords[] = {
      11,-28,
      1,-28,
      -1,-29,
      -2,-30,
      11,-30
   };
   int pedalHousingDepth = 2;
   drawExtrusion(pedalHousingCoords,pedalHousingLen,pedalHousingDepth,0,0,0);

   //Increase specular highlights for objects that reflect more
   float Specular[]  = {0.6,0.6,0.6,1.0};
   glLightfv(GL_LIGHT0,GL_SPECULAR,Specular);
   glMaterialf(GL_FRONT,GL_SHININESS,pow(2.0,4));


   glColor3f(0.3,0.3,0.3);
   //draw key sides with coords
   int keySideDepth = 1;
   int keySideCoords[] = { 
      -4,1,
      -10,1,
      -10,0,
      -4,0
   };
   int keySideCoordsLen = 8;
   drawExtrusion(keySideCoords,keySideCoordsLen,keySideDepth,0,0,27);
   drawExtrusion(keySideCoords,keySideCoordsLen,keySideDepth,0,0,-27);

   glEnable(GL_TEXTURE_2D);
   glTexEnvi(GL_TEXTURE_ENV , GL_TEXTURE_ENV_MODE , GL_MODULATE);

   glColor3f(1,1,1);

   //Draw Logo with coords
   glBindTexture(GL_TEXTURE_2D,textures[4]); // logo texture
   int logoDepth = 2;
   int logoCoords[] = {
      -4,3,
      -5,0,
      -4,0,
      -3,3
      };
   int logoCoordsLen = 8;
   glPushMatrix();
   drawExtrusion(logoCoords,logoCoordsLen,logoDepth,0.3,1.8,-24);
   glPopMatrix();

   //Draw controls
   glBindTexture(GL_TEXTURE_2D,textures[5]); // control texture
   int controlsDepth = 2;
   int controlsCoords[] = {
      -4,3,
      -5,0,
      -4,0,
      -3,3
      };
   int controlsCoordsLen = 8;
   glPushMatrix();
   drawExtrusion(controlsCoords,controlsCoordsLen,controlsDepth,0.3,1.8,-20);
   glPopMatrix();

   glDisable(GL_TEXTURE_2D);

   //draw knobs
   drawKnob(-4.3,3,-19,72);
   drawKnob(-4.3,3,-21,72);

   glColor3f(170.0/256.0,169.0/256.0,173.0/256.0);

   //draw playable oactaves
   for(int i = 0; i < 8; i++){
      glPushMatrix();
      glTranslated(0,0,-26 + i * 7);

      if(i == 7){
         for(int zpos = 0; zpos < 3; zpos++) drawWhiteKey(zpos + 0.5, 0);
         for(int zpos = 0; zpos < 3; zpos++) if(zpos != 0 && zpos != 3) drawBlackKey(zpos,0);
         glPopMatrix();
         break;
      }

      //draw one octave of keys
      for(int zpos = 0; zpos < 7; zpos++) drawWhiteKey(zpos + 0.5, i == octave ? whiteKeyDown[zpos] : 0);
      for(int zpos = 0; zpos < 7; zpos++) if(zpos != 0 && zpos != 3) drawBlackKey(zpos,i == octave ? blackKeyDown[zpos] : 0);
      glPopMatrix();
   }

   glEnable(GL_TEXTURE_2D);
   glTexEnvi(GL_TEXTURE_ENV , GL_TEXTURE_ENV_MODE , GL_MODULATE);
   glBindTexture(GL_TEXTURE_2D,textures[3]); // ribbed metal

   glColor3f(1,1,1);

   //draw front panel
   int panelDepth = 28;
   int panelCoords[] = {
      -4,3,
      -5,0,
      -4,0,
      -2,3
      };
   int panelCoordsLen = 8;
   glPushMatrix();
   glScaled(1,1,0.99);
   drawExtrusion(panelCoords,panelCoordsLen,panelDepth,-0.1,0.3,0);
   glPopMatrix();

   glDisable(GL_TEXTURE_2D);

   glColor3f(0.7,0.7,0.7);

   //increase shinyness for legs
   glMaterialf(GL_FRONT,GL_SHININESS,pow(2.0,3));

   //back right leg
   drawLeg(30,8,0,26,7,-7);
   //front right leg
   drawLeg(30,-8,0,26,-7,-7);
   //back left leg
   drawLeg(30,8,0,-26,7,7);
   //front left leg
   drawLeg(30,-8,0,-26,-7,7);

   //draw pedal leg
   drawLeg(30,8,0,0,0,0);

   glColor3f(0.1,0.1,0.1);

   glPopMatrix();
}

/**
 * @brief Draws a wall out of many planes
 * 
 * @param dim size of the wall
 * @param x x location
 * @param y y location
 * @param z z loation
 * @param rx rotate around x axis in degrees
 * @param ry rotate around y axis in degrees
 * @param rz rotate around z axis in degrees
 */
void drawWall(int dim,int x, int y, int z, int rx, int ry, int rz){
   glPushMatrix();

   //scale factor for the texture
   float texScale = 30;

   //translate and rotate given the parameters
   glTranslated(x,y,z);
   glRotatef(rx,1,0,0);
   glRotatef(ry,0,1,0);
   glRotatef(rz,0,0,1);
   int subdiv = 5;

   glPushMatrix();

   //translate so the wall can be moved about its center of geometry
   glTranslated(-dim/2,0,-dim/2);

   //draw an array of quads and assign appropriate texture coordinates
   glBegin(GL_QUADS);
   for(int i = 0; i < dim ; i += subdiv)
   {
      for(int j = 0; j < dim ; j += subdiv)
      {
         glNormal3f(0,1,0);
         glTexCoord2f(i / texScale, j / texScale); glVertex3d(i,0,j);
         glTexCoord2f( i / texScale, (j + subdiv)/texScale); glVertex3d(i,0,j  + subdiv); 
         glTexCoord2f((i + subdiv) / texScale, (j + subdiv) / texScale); glVertex3d(i + subdiv,0,j + subdiv); 
         glTexCoord2f((i + subdiv) / texScale,j / texScale); glVertex3d(i + subdiv,0,j); 

      }
   }
   glEnd();

   glPopMatrix();

   glPopMatrix();

}

/**
 * @brief Draws a flat object with a texture, allows for non-square textures (cropping)
 * 
 * @param textureSize dimension of the square texture to be applied
 * @param xStart X position of the start of the texture crop
 * @param zStart Z position of the start of the texturec rop
 * @param xDim width of texture crop
 * @param zDim height of texture crop
 * @param scale size of the object
 */
void drawFlatObject(float textureSize, float xStart, float zStart, float xDim, float zDim, float scale){
   glPushMatrix();

   //scale given params
   glScaled(scale,scale,scale);

   //draw the object and assign appropriate texture coordinates
   glBegin(GL_TRIANGLE_FAN);
      glNormal3f(0,1,0);
      glTexCoord2f((xStart + (xDim/2))/textureSize,(zStart + (zDim/2))/textureSize); glVertex3d(xDim /2,0,zDim /2);
      glTexCoord2f(xStart/textureSize,zStart/textureSize); glVertex3d(0,0,0);
      glTexCoord2f((xStart + xDim) /textureSize,zStart/textureSize); glVertex3d(xDim,0,0);
      glTexCoord2f((xStart + xDim)/textureSize,(zStart + zDim)/textureSize); glVertex3d(xDim,0,zDim);
      glTexCoord2f(xStart/textureSize,(zStart + zDim)/textureSize); glVertex3d(0,0,zDim);
      glTexCoord2f(xStart/textureSize,zStart/textureSize); glVertex3d(0,0,0);
   glEnd();

   glPopMatrix();
}

/**
 * @brief Draws a single foam panel "piece" (a triangular prism)
 * 
 */
void drawFoamPanelPiece(){
   glPushMatrix();

   //draw the endpieces
   glBegin(GL_TRIANGLES);
   glNormal3f(0,0,-1);
      glVertex3d(foamPanelCoords[0].x,foamPanelCoords[0].y,0);
      glVertex3d(foamPanelCoords[1].x,foamPanelCoords[1].y,0);
      glVertex3d(foamPanelCoords[2].x,foamPanelCoords[2].y,0);

   glNormal3f(0,0,1);
      glVertex3d(foamPanelCoords[0].x,foamPanelCoords[0].y,8);
      glVertex3d(foamPanelCoords[1].x,foamPanelCoords[1].y,8);
      glVertex3d(foamPanelCoords[2].x,foamPanelCoords[2].y,8);
   glEnd();

   //draw the faces
   glBegin(GL_QUADS);
   for(int z = 0; z < 8; z += 2){
      //face 1
      glNormal3f(1,-2,0);
      glVertex3d(foamPanelCoords[0].x,foamPanelCoords[0].y,z);
      glVertex3d(foamPanelCoords[0].x,foamPanelCoords[0].y,z + 2);
      glVertex3d(foamPanelCoords[1].x,foamPanelCoords[1].y,z + 2);
      glVertex3d(foamPanelCoords[1].x,foamPanelCoords[1].y,z);
      
      //face 2
      glNormal3f(1,2,0);
      glVertex3d(foamPanelCoords[1].x,foamPanelCoords[1].y,z);
      glVertex3d(foamPanelCoords[1].x,foamPanelCoords[1].y,z + 2);
      glVertex3d(foamPanelCoords[2].x,foamPanelCoords[2].y,z + 2);
      glVertex3d(foamPanelCoords[2].x,foamPanelCoords[2].y,z);

      //face 3
      glNormal3f(-1,0,0);
      glVertex3d(foamPanelCoords[2].x,foamPanelCoords[2].y,z);
      glVertex3d(foamPanelCoords[2].x,foamPanelCoords[2].y,z + 2);
      glVertex3d(foamPanelCoords[0].x,foamPanelCoords[0].y,z + 2);
      glVertex3d(foamPanelCoords[0].x,foamPanelCoords[0].y,z);
   }
   glEnd();

   glPopMatrix();

}

//Draws a foam panel by stacking multiple "panel pieces"
void drawFoamPanel(){
   glPushMatrix();

   drawFoamPanelPiece();
   for(int xpanels = 0; xpanels < 2; xpanels++ ){
      glPushMatrix();
      for(int ypanels = 0; ypanels < 2; ypanels++){
         glPushMatrix();
         for(int height = 0; height < 4; height++){
            drawFoamPanelPiece();
            glTranslated(0,2,0);//move up to draw next panel piece
         }
         glPopMatrix();
         glRotatef(90,1,0,0); //rotate panel out of the way
      }
      glPopMatrix();

      glRotatef(180,1,0,0);//rotate panels out of the way
   }

   glPopMatrix();
}

//draws an array of foam panels
void drawFoamPanelArray(){
   glPushMatrix();

   glScaled(1.5,1.5,1.5);

   for(int panel = 0; panel < 3; panel++){

      //draw initial panel
      glColor3f(0,0,0);
      drawFoamPanel();

      //top right corner
      glPushMatrix();
         glTranslated(0,16,16);
         drawFoamPanel();
      glPopMatrix();

      //panel to the right
      glPushMatrix();
         glTranslated(0,0,16);
         glColor3f(1,0,0);
         drawFoamPanel();
      glPopMatrix();

      //panel above
      glPushMatrix();
         glTranslated(0,16,0);
         glColor3f(1,0,0);
         drawFoamPanel();
      glPopMatrix();

      glTranslated(0,0,35);
      }

   glPopMatrix();
}

/**
 * @brief Draws all background elements
 * 
 * @param textures An array of textures to be applied
 */
void drawBackground(unsigned int textures[]){
   glColor3f(1,1,1);

   //level of the floor
   int floorLevel = -30;

   //dimension of room
   int dim = 180;

   glPushMatrix();

   //scale room
   glScaled(0.2,0.2,0.2);

   //Enable textures
   glEnable(GL_TEXTURE_2D);
   glTexEnvi(GL_TEXTURE_ENV , GL_TEXTURE_ENV_MODE , GL_MODULATE);
   glBindTexture(GL_TEXTURE_2D,textures[0]); // bind wood texture

   //draw floor
   drawWall(dim,0,floorLevel,0,0,0,0);

   //draw carpet
   glPushMatrix();
      glBindTexture(GL_TEXTURE_2D,textures[6]); // bind carpet texture

      glRotatef(90,0,1,0);
      glTranslated(-40,-29.5,-60);
      drawFlatObject(512,50,0,400,512,0.2);
   glPopMatrix();

   glBindTexture(GL_TEXTURE_2D,textures[1]); //bind paint texture
   glColor3f(0.94,0.8875,0.7898); //color of the walls

   //draw ceiling
   drawWall(dim,0,floorLevel + 90,0,0,0,180);
   
   //draw z facing walls
   drawWall(dim,0,0,-dim/2,90,0,0);
   drawWall(dim,0,0,dim/2,-90,0,0);

   //draw x facing walls
   drawWall(dim,dim/2,0,0,0,180,-90);
   drawWall(dim,-dim/2,0,0,0,180,90);

   //color of the baseboards
   glColor3f(45.0/256.0,27.0/256,8.0/256);

   //draw baseboards using coords
   int backDepth = 100;
   int backCoords[] = {  
      1,0,
      1,5,
      0,5,
      0,0
   };
   int backCoordsLen = 8;

   drawExtrusion(backCoords,backCoordsLen,backDepth,89.5,-30,0);
   drawExtrusion(backCoords,backCoordsLen,backDepth,-89.5,-30,0);

   glPushMatrix();
      glRotatef(90,0,1,0);
      drawExtrusion(backCoords,backCoordsLen,10,89.5,-30,83);
      drawExtrusion(backCoords,backCoordsLen,backDepth,89.5,-30,-64);
      drawExtrusion(backCoords,backCoordsLen,backDepth,-89.5,-30,0);
   glPopMatrix();

   
   glBindTexture(GL_TEXTURE_2D,textures[7]);//door texture

   //draw door
   glColor3f(1,1,1);
   glPushMatrix();
      glTranslated(73,-30,-89.5);
      glRotatef(180,0,1,0);
      glRotatef(-90,1,0,0);
      drawFlatObject(512,0,0,256,512,0.15);
   glPopMatrix();

   glBindTexture(GL_TEXTURE_2D,textures[8]);//jack texture

   //draw jack
   glColor3f(1,1,1);
   glPushMatrix();
      glTranslated(89.5,0,30);
      glRotatef(90,0,1,0);
      glRotatef(-90,1,0,0);
      drawFlatObject(512,0,0,512,512,0.1);
   glPopMatrix();

   glBindTexture(GL_TEXTURE_2D,textures[9]);//ray texture

   //draw ray
   glColor3f(1,1,1);
   glPushMatrix();
      glRotatef(90,0,1,0);
      glTranslated(89.5,0,0);
      glRotatef(90,0,1,0);
      glRotatef(-90,1,0,0);
      drawFlatObject(512,0,0,512,512,0.1);
   glPopMatrix();

   //disable textures for foam panels
   glDisable(GL_TEXTURE_2D);  

   //draw foam panels

   //make panels not shiny
   glMaterialf(GL_FRONT,GL_SHININESS,pow(2.0,20));

   glPushMatrix();

      glPushMatrix();
         glRotatef(90,0,1,0);
         glTranslated(-89.5,10,-65);

         drawFoamPanelArray();
      glPopMatrix();

      glRotatef(-90,0,1,0);
   
      glPushMatrix();
         glRotatef(90,0,1,0);
         glTranslated(-89.5,10,-65);

         drawFoamPanelArray();
      glPopMatrix();

   glPopMatrix();

   glPopMatrix();
}
/*
 *  Draw a ball
 *     at (x,y,z)
 *     radius (r)
 */
static void ball(double x,double y,double z,double r)
{
   //  Save transformation
   glPushMatrix();
   //  Offset, scale and rotate
   glTranslated(x,y,z);
   glScaled(r,r,r);
   //  Bands of latitude
   glColor3f(1,1,0);
   for (int ph=-90;ph<90;ph+=10)
   {
      glBegin(GL_QUAD_STRIP);
      for (int th=0;th<=360;th+=20)
      {
         Vertex(th,ph);
         Vertex(th,ph+10);
      }
      glEnd();
   }
   //  Undo transofrmations
   glPopMatrix();
}

/*
 *  Draw the Keyboard
 *  Reused and modified from ex21
 *    mode      Projection mode (1=perspective,0=orthogonal)
 *    side      Two sided lighting (true/false)
 *    ntex      Enable textures (true/false)
 *    axes      Draw axes (true/false)
 *    light     Enable lighting (true/false)
 *    th        View azimuth (degrees)
 *    ph        View elevation (degrees)
 *    dim       Dimension of scene
 *    Th        Spotlight azimuth (degrees)
 *    Ph        Spotlight elevation (degrees)
 *    X         Spotlight X
 *    Y         Spotlight Y
 *    Z         Spotlight Z
 *    emission  Emission light intensity (0-100)
 *    ambient   Ambient  light intensity (0-100)
 *    diffuse   Diffuse  light intensity (0-100)
 *    specular  Specular light intensity (0-100)
 *    shininess Shininess (power of two)
 *    sco       Spotlight Cut-off Angle
 *    Exp       Spotlight exponent
 *    at0       Light Constant  Attenuation (0-100)
 *    at1       Light Linear    Attenuation (0-100)
 *    at2       Light Quadratic Attenuation (0-100)
 *    num       Number of quads on wall
 *    inf       Light at infinity (0 or 1)
 *    smooth    Gouraud interpolation (true/false)
 *    local     Local light mode (true/false)
 */
void rhodes(int mode,int side,int ntex,int axes,int light,
           int th,int ph,double dim,int Th,int Ph,float X,float Y,float Z,
           int emission,int ambient,int diffuse,int specular,int shininess,
           float sco,float Exp,int at0,int at1,int at2,
           int num,int inf,int smooth,int local,int octave, int whiteKeyDown[],int blackKeyDown[],unsigned int textures[])
{
   //  Light position
   float Position[] = {X+ 6 * Cos(Th),Y,Z+ 6 * Sin(Th),1-inf};
   //  Translate shininess power to value (-1 => 0)
   float shiny = shininess<0 ? 0 : pow(2.0,shininess);
   //  Erase the window and the depth buffer
   glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
   //  Enable Z-buffering in OpenGL
   glEnable(GL_DEPTH_TEST);

   //enable polygon and line smoothing
   glEnable(GL_LINE_SMOOTH);
   glEnable(GL_POLYGON_SMOOTH);

   //  Undo previous transformations
   glLoadIdentity();
   //  Perspective - set eye position
   if (mode)
   {
      double Ex = -2*dim*Sin(th)*Cos(ph);
      double Ey = +2*dim        *Sin(ph);
      double Ez = +2*dim*Cos(th)*Cos(ph);
      gluLookAt(Ex,Ey,Ez , 0,0,0 , 0,Cos(ph),0);
   }
   //  Orthogonal - set world orientation
   else
   {
      glRotatef(ph,1,0,0);
      glRotatef(th,0,1,0);
   }
   glShadeModel(smooth?GL_SMOOTH:GL_FLAT);
   //  Light switch
   if (light)
   {
      //  Translate intensity to color vectors
      float Ambient[]   = {0.01*ambient ,0.01*ambient ,0.01*ambient ,1.0};
      float Diffuse[]   = {0.01*diffuse ,0.01*diffuse ,0.01*diffuse ,1.0};
      float Specular[]  = {0.01*specular,0.01*specular,0.01*specular,1.0};
      //  Spotlight color and direction
      float yellow[] = {1.0,1.0,1.0,1.0};
      float Direction[] = {Cos(Th)*Sin(Ph),Sin(Th)*Sin(Ph),-Cos(Ph),0};
      //  Draw light position as ball (still no lighting here)
      ball(Position[0],Position[1],Position[2] , 0.1);
      //  OpenGL should normalize normal vectors
      glEnable(GL_NORMALIZE);
      //  Enable lighting
      glEnable(GL_LIGHTING);
      //  Location of viewer for specular calculations
      glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER,local);
      //  Two sided mode
      glLightModeli(GL_LIGHT_MODEL_TWO_SIDE,side);
      //  glColor sets ambient and diffuse color materials
      glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
      glEnable(GL_COLOR_MATERIAL);
      //  Set specular colors
      glMaterialfv(GL_FRONT,GL_SPECULAR,yellow);
      glMaterialf(GL_FRONT,GL_SHININESS,shiny);
      //  Enable light 0
      glEnable(GL_LIGHT0);
      //  Set ambient, diffuse, specular components and position of light 0
      glLightfv(GL_LIGHT0,GL_AMBIENT ,Ambient);
      glLightfv(GL_LIGHT0,GL_DIFFUSE ,Diffuse);
      glLightfv(GL_LIGHT0,GL_SPECULAR,Specular);
      glLightfv(GL_LIGHT0,GL_POSITION,Position);
      // Set spotlight parameters
      glLightfv(GL_LIGHT0,GL_SPOT_DIRECTION,Direction);
      glLightf(GL_LIGHT0,GL_SPOT_CUTOFF,sco);
      glLightf(GL_LIGHT0,GL_SPOT_EXPONENT,Exp);
      //  Set attenuation
      glLightf(GL_LIGHT0,GL_CONSTANT_ATTENUATION ,at0/100.0);
      glLightf(GL_LIGHT0,GL_LINEAR_ATTENUATION   ,at1/100.0);
      glLightf(GL_LIGHT0,GL_QUADRATIC_ATTENUATION,at2/100.0);
   }
   else
      glDisable(GL_LIGHTING);

   // Draw the bakground
   drawBackground(textures);

   //draw the keyboard
   drawFenderRhodes(octave,whiteKeyDown,blackKeyDown,textures);

   //  Draw axes - no lighting from here on
   glDisable(GL_LIGHTING);
   glColor3f(1,1,1);
   if (axes)
   {
      const double len=2.0;  //  Length of axes
      glBegin(GL_LINES);
      glVertex3d(0.0,0.0,0.0);
      glVertex3d(len,0.0,0.0);
      glVertex3d(0.0,0.0,0.0);
      glVertex3d(0.0,len,0.0);
      glVertex3d(0.0,0.0,0.0);
      glVertex3d(0.0,0.0,len);
      glEnd();
      //  Label axes
      glRasterPos3d(len,0.0,0.0);
      Print("X");
      glRasterPos3d(0.0,len,0.0);
      Print("Y");
      glRasterPos3d(0.0,0.0,len);
      Print("Z");
   }
   ErrCheck("display");
   glFlush();
}



