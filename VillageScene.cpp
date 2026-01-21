#define GLUT_DISABLE_ATEXIT_HACK
#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>


static bool  v_isNight    = false;
static bool  v_isRaining  = false;

static float v_speed      = 1.0f;
static float v_camX       = 0.0f;
static float v_time       = 0.0f;

static float v_wind       = 0.0f;
static bool  v_windDir    = true;

static float v_sunX       = 100.0f;
//static float v_cloud1     = 120.0f;
static float v_cloud2     = 420.0f;
static float v_cloud3     = 680.0f;
static float v_birdX      = 900.0f;

static float v_boatX      = 450.0f;

static float v_smokeT     = 0.0f;

struct VRain { float x, y, s; };
static VRain v_rainDrops[180];


static void v_cloud(float x, float y, float s);
static void v_circle(float cx, float cy, float r, int seg = 48);
static void v_ellipse(float cx, float cy, float rx, float ry, int seg = 48);
static void v_rect(float x, float y, float w, float h);
static void v_tri(float x1, float y1, float x2, float y2, float x3, float y3);
static void v_line(float x1, float y1, float x2, float y2, float w = 1.0f);
static void v_drawHut(float x, float y, float s);
static void v_drawFence(float x, float y, float w);


static void v_circle(float cx, float cy, float r, int seg){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i=0;i<=seg;i++){
        float th = 2.0f * 3.1415926f * (float)i/(float)seg;
        glVertex2f(cx + r*cosf(th), cy + r*sinf(th));
    }
    glEnd();
}
static void v_ellipse(float cx, float cy, float rx, float ry, int seg){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0;i<=seg;i++){
        float th = 2.0f * 3.1415926f * (float)i/(float)seg;
        glVertex2f(cx + rx*cosf(th), cy + ry*sinf(th));
    }
    glEnd();
}
static void v_rect(float x,float y,float w,float h){
    glBegin(GL_QUADS);
    glVertex2f(x,y);     glVertex2f(x+w,y);
    glVertex2f(x+w,y+h); glVertex2f(x,y+h);
    glEnd();
}
static void v_tri(float x1,float y1,float x2,float y2,float x3,float y3){
    glBegin(GL_TRIANGLES);
    glVertex2f(x1,y1); glVertex2f(x2,y2); glVertex2f(x3,y3);
    glEnd();
}
static void v_line(float x1,float y1,float x2,float y2,float w){
    glLineWidth(w);
    glBegin(GL_LINES);
    glVertex2f(x1,y1); glVertex2f(x2,y2);
    glEnd();
    glLineWidth(1.0f);
}
static float v_clamp(float x,float a,float b){
    if(x<a) return a;
    if(x>b) return b;
    return x;
}

static void v_cloud(float x,float y,float s)
{
    if(v_isNight)

    {glColor3f(0.55f, 0.58f, 0.65f);}
    else if(v_isRaining)
        {
            glColor3f(0.65f, 0.68f, 0.72f);
        }
    else
          {
             glColor3f(1.0f, 1.0f, 1.0f);}

    v_ellipse(x,y,85*s, 26*s, 64);

    v_ellipse(x - 45*s, y + 18*s,  38*s, 28*s, 64);
    v_ellipse(x - 10*s, y + 28*s,  45*s, 34*s, 64);
    v_ellipse(x + 30*s, y + 22*s,  42*s, 30*s, 64);
    v_ellipse(x + 65*s, y + 14*s,  34*s, 26*s, 64);


    v_ellipse(x + 10*s, y - 6*s,   78*s, 22*s, 64);
}

static void v_drawBridge(){
    float x = 520;
    float bridgeW = 160.0f;

    glColor3f(0.35f, 0.22f, 0.12f);
    v_rect(x, 100, bridgeW, 35);

    glColor3f(0.25f, 0.15f, 0.08f);
    v_line(x, 140, x+160, 140, 3.0f);
    v_line(x, 100, x+160, 100, 3.0f);

    for(int i=0; i<=160; i+=20){
        v_line(x+i, 100, x+i, 140, 2.0f);
    }
}

static void v_drawBoat(){
    float bx = v_boatX;
    float by = 60.0f;

    glColor3f(0.25f, 0.15f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(bx, by);
    glVertex2f(bx + 80, by);
    glVertex2f(bx + 100, by + 20);
    glVertex2f(bx - 20, by + 20);
    glEnd();

    glColor3f(0.15f, 0.10f, 0.05f);
    v_rect(bx + 10, by + 20, 60, 15);
}

static void v_drawSky(){
    glBegin(GL_QUADS);
    if(!v_isNight){
        if(v_isRaining) glColor3f(0.40f,0.45f,0.52f);
        else            glColor3f(0.50f,0.80f,1.00f);
        glVertex2f(0,600); glVertex2f(800,600);
        glColor3f(0.86f,0.95f,1.00f);
        glVertex2f(800,320); glVertex2f(0,320);
    }else{
        glColor3f(0.01f,0.01f,0.08f);
        glVertex2f(0,600); glVertex2f(800,600);
        glColor3f(0.05f,0.05f,0.20f);
        glVertex2f(800,320); glVertex2f(0,320);
    }
    glEnd();

    if(v_isNight && !v_isRaining){
        glColor3f(1,1,1);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        for(int i=0;i<110;i++){
            float sx = (float)((i*37 + 19) % 800);
            float sy = 360.0f + (float)((i*53 + 11) % 230);
            glVertex2f(sx,sy);
        }
        glEnd();
        glPointSize(1.0f);
    }
}

static void v_drawSunMoon(){
    if(!v_isNight){
        if(!v_isRaining) {
            glColor3f(1.0f,0.90f,0.15f);
            v_circle(v_sunX, 520, 30, 64);
            glColor3f(1.0f,0.95f,0.55f);
            v_ellipse(v_sunX, 520, 48, 38, 64);
        }
    }else{
        glColor3f(0.92f,0.92f,0.88f);
        v_circle(690, 530, 24, 64);
        glColor3f(0.05f,0.05f,0.20f);
        v_circle(702, 538, 22, 64);
    }
}

static void v_mountain(float x,float y,float w,float h,float shade){
    glColor3f(0.18f*shade,0.40f*shade,0.22f*shade);
    v_tri(x,y, x+w*0.5f,y+h, x+w,y);
    if(!v_isNight){
        glColor3f(0.92f*shade,0.92f*shade,0.96f*shade);
        v_tri(x+w*0.42f,y+h*0.74f, x+w*0.5f,y+h, x+w*0.58f,y+h*0.74f);
    }
}

static void v_drawHills(){
    float shadeFar  = v_isNight ? 0.55f : 0.85f;
    float shadeNear = v_isNight ? 0.45f : 0.75f;

    v_mountain(-140, 260, 330, 190, shadeFar);
    v_mountain( 120, 240, 380, 220, shadeFar);
    v_mountain( 420, 255, 360, 190, shadeFar);
    v_mountain( 650, 235, 360, 235, shadeFar);

    v_mountain(-90, 210, 380, 220, shadeNear);
    v_mountain( 260, 200, 440, 240, shadeNear);
    v_mountain( 610, 205, 440, 235, shadeNear);
}

static void v_drawClouds(){
    float baseY = v_isNight ? 485.0f : 500.0f;

    v_cloud(v_cloud2, baseY + 35,  0.85f);
    v_cloud(v_cloud3, baseY - 20,  0.95f);
}

static void v_drawFarmland(){
    if(v_isNight) glColor3f(0.05f,0.16f,0.05f);
    else          glColor3f(0.20f,0.58f,0.20f);
    v_rect(0,0,800,300);

    glBegin(GL_QUADS);
    if(v_isNight) glColor3f(0.04f,0.13f,0.04f);
    else          glColor3f(0.14f,0.52f,0.16f);
    glVertex2f(0,300); glVertex2f(800,300);

    if(v_isNight) glColor3f(0.06f,0.18f,0.06f);
    else          glColor3f(0.24f,0.65f,0.24f);
    glVertex2f(800,160); glVertex2f(0,160);
    glEnd();

    glColor3f(v_isNight?0.06f:0.15f, v_isNight?0.20f:0.45f, v_isNight?0.06f:0.15f);
    glLineWidth(2);
    for(int i=-240;i<1040;i+=60){
        glBegin(GL_LINES);
        glVertex2f(i, 300);
        glVertex2f(i - 120, 0);
        glEnd();
    }
    glLineWidth(1);
}

static void v_drawRiver(){
    if(v_isNight) {glColor3f(0.05f,0.10f,0.22f);}
    else         { glColor3f(0.18f,0.55f,0.78f);}

    glBegin(GL_POLYGON);
    glVertex2f(360, 0);
    glVertex2f(760, 300);
    glVertex2f(900, 300);
    glVertex2f(560, 0);
    glEnd();

    glColor3f(v_isNight?0.03f:0.08f, v_isNight?0.12f:0.40f, v_isNight?0.05f:0.15f);
    v_line(360, 0,   760, 300, 2.0f);
    v_line(560, 0,   900, 300, 2.0f);
}

static void v_drawRoad(){
    glColor3f(v_isNight?0.20f:0.55f, v_isNight?0.18f:0.45f, v_isNight?0.14f:0.35f);
    v_rect(0, 0, 800, 40);
}

static void v_drawHut(float x,float y,float s){
    float w=110*s, h=70*s;
    if(v_isNight) glColor3f(0.40f,0.35f,0.25f);
    else          glColor3f(0.80f,0.70f,0.50f);
    v_rect(x,y,w,h);
    glColor3f(0.20f,0.10f,0.05f);
    v_rect(x+w*0.40f, y, w*0.22f, h*0.70f);
    if(v_isNight) {glColor3f(1.0f,0.80f,0.20f);}
    else          {glColor3f(0.30f,0.20f,0.10f);}
    v_rect(x+w*0.10f, y+h*0.45f, w*0.18f, h*0.22f);
    glColor3f(0.50f,0.40f,0.20f);
    v_tri(x-15*s, y+h, x+w+15*s, y+h, x+w*0.50f, y+h+52*s);
}

static void v_drawVillage(){
    v_drawHut( 50, 180, 1.00f);
    v_drawHut(220, 190, 0.95f);
}

static void v_drawTree(float x,float y,float s){
    float sway = (sinf(v_time*1.8f + x*0.01f) * 6.0f + v_wind*4.0f) * 0.3f;
    glColor3f(v_isNight?0.14f:0.40f, v_isNight?0.10f:0.25f, v_isNight?0.06f:0.12f);
    v_rect(x-5*s, y, 10*s, 65*s);
    glColor3f(v_isNight?0.05f:0.10f, v_isNight?0.20f:0.48f, v_isNight?0.08f:0.16f);
    v_circle(x + sway, y+78*s, 22*s, 48);
    v_circle(x-15*s + sway, y+65*s, 18*s, 48);
    v_circle(x+15*s + sway, y+65*s, 18*s, 48);
    v_circle(x + sway, y+100*s, 15*s, 48);
}

static void v_drawDateTree(float x,float y,float s){
    glColor3f(v_isNight?0.14f:0.35f, v_isNight?0.10f:0.20f, v_isNight?0.06f:0.10f);
    v_rect(x, y, 12*s, 120*s);
    glColor3f(0.2f, 0.15f, 0.1f);
    for(int i=0; i<10; i++) v_line(x, y+i*12*s, x+12*s, y+i*12*s+5, 1.0f);{
    glPushMatrix();}
    glTranslatef(x+6*s, y+120*s, 0);
    glColor3f(v_isNight?0.06f:0.00f, v_isNight?0.22f:0.45f, v_isNight?0.08f:0.00f);
    for(int i=0;i<360;i+=45){
        glPushMatrix();
        glRotatef((float)i, 0,0,1);
        glBegin(GL_TRIANGLES);
        glVertex2f(0,0); glVertex2f(55*s,-12*s); glVertex2f(45*s,12*s);
        glEnd();
        glPopMatrix();
    }
    glColor3f(0.45f, 0.25f, 0.15f);
    v_circle(-10*s, -15*s, 8*s);
    glColor3f(0.1f, 0.1f, 0.1f);
    v_line(-10*s, -15*s, 0, 0, 1.0f);
    glPopMatrix();
}

static void v_drawTrees(){
    v_drawTree(40, 165, 1.10f);
    v_drawTree(160,155, 1.00f);
    v_drawDateTree(330, 148, 1.10f);
    v_drawDateTree(280, 95, 1.00f);
}

static void v_drawBirds(){
    float bx = v_birdX;
    float by = v_isNight ? 470.0f : 480.0f;
    glColor3f(v_isNight?0.85f:0.10f, v_isNight?0.85f:0.10f, v_isNight?0.85f:0.10f);
    for(int i=0;i<6;i++){
        float x = bx - i*35.0f;
        float y = by + 10.0f*sinf(v_time*1.4f + i*0.7f);
        v_line(x,y, x+12,y+8, 2.0f);
        v_line(x+12,y+8, x+24,y, 2.0f);
    }
}

static void v_drawSmoke(){
    float hutX = 220.0f;
    float hutY = 190.0f;
    float baseX = hutX + 55.0f;
    float baseY = hutY + 70.0f + 34.0f;
    for(int i=0;i<7;i++){
        float p = v_smokeT + i*0.38f;
        float x = baseX + 14.0f*sinf(p*1.2f);
        float y = baseY + p*40.0f;
        float shade = v_isNight ? 0.45f : 0.70f;
        glColor3f(shade,shade,shade);
        v_ellipse(x,y, 9.0f, 7.0f, 36);
    }
}

static void v_drawForeground(){
    glColor3f(v_isNight?0.05f:0.10f, v_isNight?0.22f:0.55f, v_isNight?0.08f:0.16f);
    for(int i=0;i<120;i++){
        float x = i*7.0f;
        float sway = 6.0f*sinf(v_time*2.2f + i*0.4f);
        v_line(x, 0, x+sway, 22, 1.0f);
    }
}

static void v_drawRain(){
    if(!v_isRaining) return;
    glColor3f(0.75f,0.85f,1.0f);
    glBegin(GL_LINES);
    for(int i=0;i<180;i++){
        glVertex2f(v_rainDrops[i].x, v_rainDrops[i].y);
        glVertex2f(v_rainDrops[i].x - 6.0f, v_rainDrops[i].y - 18.0f);
    }
    glEnd();
}

static void v_drawFence(float x,float y,float w){
    glColor3f(0.4f, 0.3f, 0.15f);
    for(int i=0; i<(int)(w/16); i++) v_rect(x + i*16.0f, y, 4, 35);
    v_rect(x, y+25, w, 3);
}


void Village_init(){
    v_isNight = false; v_isRaining = false; v_speed = 1.0f; v_camX = 0.0f;
    v_time = 0.0f; v_wind = 0.0f; v_windDir = true;
    v_sunX = 100.0f;  v_cloud2 = 420.0f; v_cloud3 = 680.0f;
    v_birdX = 900.0f; v_smokeT = 0.0f; v_boatX = 450.0f;
    for(int i=0;i<180;i++){
        v_rainDrops[i].x = (float)(rand()%800);
        v_rainDrops[i].y = (float)(rand()%600);
        v_rainDrops[i].s = (float)(4 + rand()%8);
    }
}

void Village_update(){
    float s = v_speed;
    v_time += 0.016f * s;
     v_cloud2 += 0.22f * s; v_cloud3 += 0.18f * s;
     if(v_cloud2 > 920) v_cloud2 = -160; if(v_cloud3 > 920) v_cloud3 = -180;
    v_birdX -= 1.10f * s; if(v_birdX < -200) v_birdX = 920;
    if(v_windDir) v_wind += 0.04f; else v_wind -= 0.04f;
    if(v_wind > 2.0f || v_wind < -2.0f) v_windDir = !v_windDir;
    v_smokeT += 0.016f * s; if(v_smokeT > 10.0f) v_smokeT = 0.0f;



    if(v_isRaining){
        for(int i=0;i<180;i++){
            v_rainDrops[i].y -= v_rainDrops[i].s * s;
            if(v_rainDrops[i].y < 0){
                v_rainDrops[i].y = 600;
                v_rainDrops[i].x = (float)(rand()%800);
            }
        }
    }
}

void Village_draw(){
    glLoadIdentity();
    v_drawSky();
    v_drawSunMoon();
    v_drawClouds();
    v_drawHills();
    v_drawFarmland();
    v_drawRiver();
    v_drawBoat();
    v_drawBridge();
    v_drawRoad();
    v_drawVillage();
    v_drawFence(70, 150, 220);
    v_drawTrees();
    v_drawBirds();
    v_drawSmoke();
    v_drawForeground();
    v_drawRain();
    glFlush();
}

void Village_key(unsigned char key){
    if(key=='n' || key=='N') v_isNight = !v_isNight;
    else if(key=='r' || key=='R') v_isRaining = !v_isRaining;
    else if(key=='+' || key=='='){ v_speed += 0.2f; v_speed = v_clamp(v_speed, 0.2f, 3.0f); }
    else if(key=='-' || key=='_'){ v_speed -= 0.2f; v_speed = v_clamp(v_speed, 0.2f, 3.0f); }
    else if(key=='0'){ Village_init(); }
}

