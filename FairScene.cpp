#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>

    static bool isNight = true;
    static bool lightsOn = true;
    static float speed = 1.0f;

    static float wheelAngle = 0.0f;
    static float carAngle   = 0.0f;
    static float timeValue  = 0.0f;

    static float wheelerX = -100.0f;

    struct Balloon
            {
                float x,y,r,g,b,vy;
                    };
    struct Firefly
         {
                float x,y;
                     };
    struct Firework
            {
                float x,y,radius,life;
                 };

static Balloon balloons[12];
static Firefly fireflies[40];
static Firework fireworks[6];


void drawCircle(float cx,float cy,float r,int seg=40)
                    {
                    glBegin(GL_TRIANGLE_FAN);
                    glVertex2f(cx,cy);
                    for(int i=0;i<=seg;i++){
                        float a=2*3.1416f*i/seg;
                        glVertex2f(cx+r*cos(a),cy+r*sin(a));
                                                    }
                    glEnd();
                                    }

void drawRect(float x,float y,float w,float h)
        {
            glBegin(GL_QUADS);
            glVertex2f(x,y); glVertex2f(x+w,y);
            glVertex2f(x+w,y+h); glVertex2f(x,y+h);
            glEnd();
                    }

void drawLine(float x1,float y1,float x2,float y2,float w=1)
                {
                    glLineWidth(w);
                    glBegin(GL_LINES);
                    glVertex2f(x1,y1); glVertex2f(x2,y2);
                    glEnd();
                    glLineWidth(1);
                                    }

void drawSky()
          {
            glBegin(GL_QUADS);
            if(isNight)
                {
                    glColor3f(0.02f,0.02f,0.1f);
                    glVertex2f(0,600);
                    glVertex2f(800,600);
                    glColor3f(0.05f,0.05f,0.25f);
                    glVertex2f(800,250);
                    glVertex2f(0,250);
                        }
        else
            {
                glColor3f(0.6f,0.4f,0.6f);
                glVertex2f(0,600);
                glVertex2f(800,600);
                glColor3f(1.0f,0.7f,0.3f);
                glVertex2f(800,250); glVertex2f(0,250);
                        }
      glEnd();

    if(isNight)
        {
        glColor3f(1,1,1);
        drawCircle(700,520,25);
        glColor3f(0.02f,0.02f,0.1f);
        drawCircle(715,530,25);
                }
}
void drawGround()
        {
           glColor3f(0.1f,0.3f,0.1f);
           drawRect(0,0,800,250);
                     }


void drawTree(float x,float y)
                        {
                            glColor3f(0.4f,0.2f,0.1f);
                            drawRect(x-5,y,10,50);
                            glColor3f(0.1f,0.5f,0.2f);
                            drawCircle(x,y+65,25);
                                                }


void drawLight(float x, float y){
    if(!lightsOn) return;

    glColor3f(0.3f,0.3f,0.3f);
    drawRect(x-3,y-60,6,60);

    glColor3f(1,1,0.6f);
    drawCircle(x,y,6);

    glColor3f(1,1,0.3f);
    drawCircle(x,y,12);
}

void drawStall(float x,float y,float r,float g,float b)
        {
                glColor3f(0.4f,0.2f,0.1f);
                drawRect(x,y,100,50);
                glColor3f(r,g,b);
                drawRect(x,y+50,100,20);
                            }

void drawAllStalls()
        {
            drawStall(60,80,1,0,0);
            drawStall(180,80,0,1,0);
            drawStall(300,80,0,0,1);
            drawStall(420,80,1,1,0);
            drawStall(540,80,1,0,1);
            drawStall(660,80,0,1,1);
                        }


void drawFerrisWheel(float x,float y)
        {
            glColor3f(0.6f,0.6f,0.6f);
            drawLine(x,y,x-50,y-150,3);
            drawLine(x,y,x+50,y-150,3);

            glPushMatrix();
            glTranslatef(x,y,0);
            glRotatef(wheelAngle,0,0,1);

            glBegin(GL_LINE_LOOP);
    for(int i=0;i<360;i+=10)
        {
        float a=i*3.1416f/180;
        glVertex2f(90*cos(a),90*sin(a));
                }
    glEnd();


    glBegin(GL_LINES);
    for(int i=0;i<360;i+=45)
        {
        float a=i*3.1416f/180;
        glVertex2f(0,0);
        glVertex2f(90*cos(a),90*sin(a));
    }
    glEnd();


    for(int i=0;i<360;i+=60)
        {
        float a=i*3.1416f/180;
        glColor3f(0.9f,0.2f,0.2f);
        drawRect(90*cos(a)-8,90*sin(a)-8,16,16);
    }

    glPopMatrix();
}


void drawMerryGoRound(float x,float y)
        {
            glColor3f(0.6f,0.3f,0.2f);
            drawCircle(x,y,55);

            glPushMatrix();
            glTranslatef(x,y,0);
            glRotatef(carAngle,0,0,1);

    for(int i=0;i<360;i+=60)
        {
        float a=i*3.1416f/180;
        glColor3f(0.2f,0.7f,0.4f);
        drawRect(35*cos(a)-7,35*sin(a)-7,14,14);
                }
    glPopMatrix();
}




void drawHuman(float x,float y)
        {
        glColor3f(1.0f,0.8f,0.6f);
        drawCircle(x,y+18,6);

        glColor3f(0.2f,0.2f,0.8f);
        drawRect(x-4,y,8,18);

        glColor3f(0,0,0);
        drawLine(x-2,y,x-6,y-12,2);
        drawLine(x+2,y,x+6,y-12,2);

        drawLine(x-4,y+12,x-12,y+6,2);
        drawLine(x+4,y+12,x+12,y+6,2);
}

void drawPeople()
    {
    for(int i=0;i<8;i++)
        drawHuman(100+i*40,40);
            }



void drawWheeler()
            {
                glColor3f(0,0,0);
                drawCircle(wheelerX,60,12);
                drawCircle(wheelerX+40,60,12);
                glColor3f(0.8f,0.2f,0.2f);
                drawRect(wheelerX,72,40,10);
                drawLine(wheelerX+40,80,wheelerX+55,95,2);
            }


void drawBalloons()
            {
    for(int i=0;i<12;i++)
        {
        glColor3f(balloons[i].r,balloons[i].g,balloons[i].b);
        drawCircle(balloons[i].x,balloons[i].y,10);
        glColor3f(0.2f,0.2f,0.2f);
        drawLine(balloons[i].x,balloons[i].y-10,balloons[i].x,balloons[i].y-25,1);
    }
}


void drawFireflies()
{
    if(!isNight || !lightsOn) return;
    glPointSize(2);
    glBegin(GL_POINTS);

    for(int i=0;i<40;i++)
        {
        glColor3f(1,1,0);
        glVertex2f(fireflies[i].x,fireflies[i].y);
    }
            glEnd();
            glPointSize(1);
}


void drawFireworks()
        {
            if(!isNight) return;

    glPointSize(3);
    for(int i=0;i<6;i++)
        {
        glBegin(GL_POINTS);
        for(int a=0;a<360;a+=15){
            float rad=a*3.1416f/180;
            glColor3f(1,(rand()%100)/100.0f,0);
            glVertex2f(
                fireworks[i].x + fireworks[i].radius*cos(rad),
                fireworks[i].y + fireworks[i].radius*sin(rad)
            );
        }
        glEnd();
    }
    glPointSize(1);
}


void Fair_init()
        {
            srand((unsigned)time(0));
            isNight=true; lightsOn=true; speed=1;
            wheelAngle=carAngle=timeValue=0;
            wheelerX=-100;

    for(int i=0;i<12;i++){
        balloons[i].x=rand()%800;
        balloons[i].y=rand()%250;
        balloons[i].r=(rand()%10)/10.0f;
        balloons[i].g=(rand()%10)/10.0f;
        balloons[i].b=(rand()%10)/10.0f;
        balloons[i].vy=0.3f;
    }
    for(int i=0;i<40;i++){
        fireflies[i].x=rand()%800;
        fireflies[i].y=250+rand()%200;
    }
    for(int i=0;i<6;i++){
        fireworks[i].x=rand()%800;
        fireworks[i].y=350+rand()%200;
        fireworks[i].radius=2;
        fireworks[i].life=60 + rand()%60;
    }
}

void Fair_update()
        {
            timeValue+=0.016f*speed;
            wheelAngle+=0.8f*speed;
            carAngle+=1.2f*speed;

    wheelerX+=1.5f*speed;
    if(wheelerX>900) wheelerX=-100;

    for(int i=0;i<12;i++)
        {
        balloons[i].y+=balloons[i].vy*speed;
        if(balloons[i].y>600) balloons[i].y=-20;
    }

    for(int i=0;i<6;i++)
        {
        fireworks[i].radius += 1.0f * speed;
        fireworks[i].life -= 1.0f * speed;

        if(fireworks[i].life<=0){
            fireworks[i].x=rand()%800;
            fireworks[i].y=350+rand()%200;
            fireworks[i].radius=2;
            fireworks[i].life=60 + rand()%60;
        }
    }
}


void Fair_draw(){
    glLoadIdentity();

    drawSky();
    drawGround();

    for(int i=0;i<8;i++)
        drawTree(40+i*100,150);

    drawAllStalls();
    drawLight(120,160);
drawLight(260,160);
drawLight(400,160);
drawLight(540,160);
drawLight(680,160);


    drawFerrisWheel(150,320);
    drawFerrisWheel(500,330);

    drawMerryGoRound(620,280);

    drawPeople();
    drawWheeler();
    drawBalloons();
    drawFireflies();
    drawFireworks();

    glFlush();
}


void Fair_key(unsigned char key){
    if(key=='n'||key=='N') isNight=!isNight;
    if(key=='l'||key=='L') lightsOn=!lightsOn;
    if(key=='+'||key=='=') speed+=0.2f;
    if(key=='-'||key=='_') speed-=0.2f;
    if(key=='f'||key=='F') lightsOn=!lightsOn;

    if(key=='r'||key=='R') Fair_init();
}
