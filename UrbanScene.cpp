#define GLUT_DISABLE_ATEXIT_HACK
#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

static bool  u_isNight   = false;
static bool  u_isRaining = false;
static float u_speed     = 1.0f;

static float u_carX   = -150.0f, u_carV   = 2.2f;
static float u_busX   =  850.0f, u_busV   = 1.4f;
static float u_trainX = -500.0f, u_trainV = 3.8f;

static float u_cloud1X =  60.0f, u_cloud2X = 320.0f, u_cloud3X = 160.0f;
static float u_heliX = -120.0f, u_blade = 0.0f;

static float u_balloonY = 320.0f, u_balloonDir = 0.25f;

static float u_personX = -80.0f, u_personV = 0.8f;

static int   u_traffic = 0;
static float u_sunY    = 420.0f;
static bool  u_sunUp   = true;

static float u_signalX = 120.0f;

struct URainDrop { float x,y,s; };
static URainDrop u_rain[100];

static float u_clamp(float v,float a,float b){
    if(v<a) return a;
    if(v>b) return b;
    return v;
}

static void u_circle(float cx,float cy,float r,int seg=50){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0;i<=seg;i++){
        float th = 2.0f*3.14159f*(float)i/(float)seg;
        glVertex2f(cx + r*cosf(th), cy + r*sinf(th));
    }
    glEnd();
}

static void u_rect(float x,float y,float w,float h){
    glBegin(GL_QUADS);
    glVertex2f(x,y);
    glVertex2f(x+w,y);
    glVertex2f(x+w,y+h);
    glVertex2f(x,y+h);
    glEnd();
}

static void u_drawSky(){
    glBegin(GL_QUADS);
    if(u_isRaining){
        glColor3f(0.3f,0.3f,0.35f); glVertex2f(0,600);
        glColor3f(0.3f,0.3f,0.35f); glVertex2f(800,600);
        glColor3f(0.5f,0.5f,0.55f); glVertex2f(800,0);
        glColor3f(0.5f,0.5f,0.55f); glVertex2f(0,0);
    }else if(!u_isNight){
        glColor3f(0.2f,0.6f,0.9f);  glVertex2f(0,600);
        glColor3f(0.2f,0.6f,0.9f);  glVertex2f(800,600);
        glColor3f(0.6f,0.9f,1.0f);  glVertex2f(800,0);
        glColor3f(0.6f,0.9f,1.0f);  glVertex2f(0,0);
    }else{
        glColor3f(0.01f,0.01f,0.08f); glVertex2f(0,600);
        glColor3f(0.01f,0.01f,0.08f); glVertex2f(800,600);
        glColor3f(0.05f,0.05f,0.2f);  glVertex2f(800,0);
        glColor3f(0.05f,0.05f,0.2f);  glVertex2f(0,0);
    }
    glEnd();

    if(u_isNight && !u_isRaining){
        glColor3f(1,1,1);
        glBegin(GL_POINTS);
        for(int i=0;i<120;i++){
            glVertex2f((float)((i*37)%800), (float)((i*53)%250 + 350));
        }
        glEnd();
    }
}

static void u_drawSunMoon(){
    if(!u_isNight){
        glColor3f(1.0f,0.8f,0.0f);
        u_circle(680,u_sunY,28);
    }else{
        glColor3f(0.9f,0.9f,0.7f);
        u_circle(680,520,20);
        glColor3f(0.01f,0.01f,0.08f);
        u_circle(690,525,20);
    }
}

static void u_drawClouds(){
    glColor3f(0.92f,0.92f,0.95f);
    u_circle(u_cloud1X,540,26); u_circle(u_cloud1X+26,540,18); u_circle(u_cloud1X-20,540,18);
    u_circle(u_cloud2X,565,22); u_circle(u_cloud2X+22,565,15); u_circle(u_cloud2X-18,565,15);
    u_circle(u_cloud3X,520,18); u_circle(u_cloud3X+18,520,12); u_circle(u_cloud3X-14,520,12);
}

static void u_drawRoad(){
    glColor3f(0.12f,0.12f,0.12f);
    u_rect(0,0,800,150);

    glColor3f(1,1,1);
    for(int i=0;i<800;i+=80) u_rect((float)i,70,40,6);
}

static void u_drawFootpath(){
    glColor3f(0.45f,0.45f,0.45f);
    u_rect(0,150,800,25);

    glColor3f(0.35f,0.35f,0.35f);
    for(int i=0;i<800;i+=50){
        glBegin(GL_LINES);
            glVertex2f((float)i,150); glVertex2f((float)i,175);
        glEnd();
    }
}

static void u_drawBuildings(){
    float xs[6] = {30, 140, 260, 380, 520, 650};
    float hs[6] = {320, 260, 360, 290, 340, 270};

    for(int b=0;b<6;b++){
        glColor3f(0.3f,0.3f,0.35f);
        u_rect(xs[b],175,110,hs[b]);

        for(int y=200;y<175+(int)hs[b];y+=35){
            for(int x=0;x<3;x++){
                if(u_isNight && ((x+y/35)%4==0)) glColor3f(1,1,0.6f);
                else if(u_isNight) glColor3f(0.1f,0.1f,0.2f);
                else glColor3f(0.55f,0.65f,0.75f);
                u_rect(xs[b]+15+x*30,(float)y,18,20);
            }
        }
    }
}

static void u_drawTrafficLight(){
    float x = u_signalX;

    glColor3f(0,0,0);
    u_rect(x,0,8,120);
    u_rect(x-10,120,28,60);

    if(u_traffic==2) glColor3f(1,0,0); else glColor3f(0.2f,0,0);
    u_circle(x+4,165,6);

    if(u_traffic==1) glColor3f(1,1,0); else glColor3f(0.2f,0.2f,0);
    u_circle(x+4,145,6);

    if(u_traffic==0) glColor3f(0,1,0); else glColor3f(0,0.2f,0);
    u_circle(x+4,125,6);

    glColor3f(1,1,1);
    u_rect(x-18,5,6,90);
}

static void u_drawCar(){
    glPushMatrix();
    glTranslatef(u_carX,25,0);

    glColor3f(0.2f,0.5f,0.9f);
    u_rect(0,20,110,35);

    glBegin(GL_POLYGON);
        glVertex2f(20,55); glVertex2f(90,55);
        glVertex2f(75,80); glVertex2f(35,80);
    glEnd();

    glColor3f(0,0,0);
    u_circle(25,20,12);
    u_circle(85,20,12);

    if(u_isNight){
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1,1,0.6f,0.35f);
        glBegin(GL_TRIANGLES);
            glVertex2f(110,45);
            glVertex2f(170,70);
            glVertex2f(170,20);
        glEnd();
        glDisable(GL_BLEND);
    }
    glPopMatrix();
}

static void u_drawBus(){
    glPushMatrix();
    glTranslatef(u_busX,95,0);

    glColor3f(0.95f,0.7f,0.1f);
    u_rect(0,10,160,55);

    glColor3f(0.1f,0.1f,0.1f);
    for(int i=0;i<4;i++) u_rect(15+i*35,35,25,20);

    glColor3f(0,0,0);
    u_circle(35,10,14);
    u_circle(125,10,14);

    glPopMatrix();
}

static void u_drawTrain(){
    glColor3f(0.1f,0.1f,0.1f);
    u_rect(0,220,800,12);

    glPushMatrix();
    glTranslatef(u_trainX,232,0);

    glColor3f(0.1f,0.1f,0.5f);
    u_rect(0,0,120,40);

    glColor3f(0.6f,0.9f,1.0f);
    u_rect(85,15,25,18);

    for(int i=1;i<4;i++){
        glColor3f(0.2f,0.2f,0.2f);
        u_rect(-(float)i*130.0f,0,120,40);

        glColor3f(1,1,0.6f);
        u_rect(-(float)i*130.0f+20,15,25,16);
        u_rect(-(float)i*130.0f+65,15,25,16);
    }
    glPopMatrix();
}

static void u_drawHeli(){
    glPushMatrix();
    glTranslatef(u_heliX,470,0);

    glColor3f(0.25f,0.25f,0.25f);
    u_circle(0,0,18);
    u_rect(-45,-3,35,6);

    glPushMatrix();
    glRotatef(u_blade,0,0,1);
    glColor3f(0.1f,0.1f,0.1f);
    u_rect(-55,-2,110,4);
    u_rect(-2,-55,4,110);
    glPopMatrix();

    glPopMatrix();
}

static void u_drawBalloon(){
    glPushMatrix();
    glTranslatef(120,u_balloonY,0);

    glColor3f(0.85f,0.25f,0.25f);
    u_circle(0,40,22);

    glColor3f(0.4f,0.2f,0.1f);
    u_rect(-10,0,20,12);

    glColor3f(0,0,0);
    glBegin(GL_LINES);
        glVertex2f(-10,12); glVertex2f(-15,28);
        glVertex2f( 10,12); glVertex2f( 15,28);
    glEnd();
    glPopMatrix();
}

static void u_drawPerson(){
    glPushMatrix();
    glTranslatef(u_personX,175,0);

    glColor3f(0.8f,0.2f,0.2f);
    u_rect(-6,20,12,20);

    glColor3f(1.0f,0.85f,0.65f);
    u_circle(0,50,8);

    glColor3f(0.1f,0.1f,0.4f);
    u_rect(-5,0,4,20);
    u_rect( 1,0,4,20);
    glPopMatrix();
}

static void u_drawRain(){
    if(!u_isRaining) return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.7f,0.7f,0.9f,0.6f);
    glLineWidth(1.0f);

    glBegin(GL_LINES);
    for(int i=0;i<100;i++){
        glVertex2f(u_rain[i].x, u_rain[i].y);
        glVertex2f(u_rain[i].x-2, u_rain[i].y-12);
    }
    glEnd();
    glDisable(GL_BLEND);
}

void Urban_init(){
    u_isNight = false;
    u_isRaining = false;
    u_speed = 1.0f;

    u_carX = -150;
    u_busX = 850;
    u_trainX = -500;

    u_cloud1X = 60;
    u_cloud2X = 320;
    u_cloud3X = 160;

    u_heliX = -120;
    u_blade = 0;

    u_balloonY = 320;
    u_balloonDir = 0.25f;

    u_personX = -80;

    u_traffic = 0;
    u_sunY = 420;
    u_sunUp = true;

    for(int i=0;i<100;i++){
        u_rain[i].x = (float)(rand()%800);
        u_rain[i].y = (float)(rand()%600);
        u_rain[i].s = (float)(3 + rand()%5);
    }
}

void Urban_update(){
    float s = u_speed;

    u_heliX += 1.2f*s;  if(u_heliX>900) u_heliX = -120;
    u_blade += 12.0f*s;

    u_personX += u_personV*s; if(u_personX>850) u_personX = -80;

    u_cloud1X += 0.4f*s;  if(u_cloud1X>900) u_cloud1X = -120;
    u_cloud2X += 0.25f*s; if(u_cloud2X>900) u_cloud2X = -120;
    u_cloud3X += 0.32f*s; if(u_cloud3X>900) u_cloud3X = -120;

    bool go = (u_traffic == 0);
    float stopLine = u_signalX - 18.0f;

    float carFront = u_carX + 110.0f;
    if(!go){
        if(carFront < stopLine) u_carX += u_carV * s;
    }else{
        u_carX += u_carV * s;
    }
    if(u_carX > 900) u_carX = -150;

    float busStopLine = 560.0f;
    if(!go){
        if(u_busX > busStopLine) u_busX -= u_busV * s;
    }else{
        u_busX -= u_busV * s;
    }
    if(u_busX < -200) u_busX = 850;

    u_trainX += u_trainV*s;
    if(u_trainX > 1100) u_trainX = -500;

    if(!u_isNight){
        if(u_sunUp) u_sunY += 0.1f*s;
        else        u_sunY -= 0.1f*s;
        if(u_sunY>520) u_sunUp=false;
        if(u_sunY<360) u_sunUp=true;
    }

    u_balloonY += u_balloonDir*s;
    if(u_balloonY>440 || u_balloonY<300) u_balloonDir = -u_balloonDir;

    if(u_isRaining){
        for(int i=0;i<100;i++){
            u_rain[i].y -= u_rain[i].s * s;
            if(u_rain[i].y < 0){
                u_rain[i].y = 600;
                u_rain[i].x = (float)(rand()%800);
            }
        }
    }
}

void Urban_draw(){
    u_drawSky();
    u_drawSunMoon();
    u_drawClouds();

    u_drawBuildings();
    u_drawBalloon();
    u_drawHeli();
    u_drawTrain();

    u_drawRoad();
    u_drawFootpath();

    u_drawBus();
    u_drawCar();

    u_drawTrafficLight();
    u_drawPerson();
    u_drawRain();

    glFlush();
}

void Urban_key(unsigned char key){
    switch(key){
        case 'n': case 'N': u_isNight = !u_isNight; break;
        case 'l': case 'L': u_isRaining = !u_isRaining; break;

        case 'r': case 'R': u_traffic = 2; break;
        case 'y': case 'Y': u_traffic = 1; break;
        case 'g': case 'G': u_traffic = 0; break;

        case '+':
            u_speed += 0.2f;
            u_speed = u_clamp(u_speed,0.2f,5.0f);
            break;
        case '-':
            u_speed -= 0.2f;
            u_speed = u_clamp(u_speed,0.2f,5.0f);
            break;
        default: break;
    }
}
