#define GLUT_DISABLE_ATEXIT_HACK
#include <windows.h>
#include <GL/glut.h>
#include <cstdlib>

void Urban_init();
void Urban_update();
void Urban_draw();
void Urban_key(unsigned char);

void River_init();
void River_update();
void River_draw();
void River_key(unsigned char);

void Village_init();
void Village_update();
void Village_draw();
void Village_key(unsigned char);

void Fair_init();
void Fair_update();
void Fair_draw();
void Fair_key(unsigned char);

int currentScene = 1;

void display(){
    glClear(GL_COLOR_BUFFER_BIT);

    if(currentScene==1) Urban_draw();
    if(currentScene==2) River_draw();
    if(currentScene==3) Village_draw();
    if(currentScene==4) Fair_draw();

    glFlush();
}

void timer(int){
    if(currentScene==1) Urban_update();
    if(currentScene==2) River_update();
    if(currentScene==3) Village_update();
    if(currentScene==4) Fair_update();

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int, int){
    if(key=='1'){currentScene=1; Urban_init();}
    if(key=='2'){currentScene=2; River_init();}
    if(key=='3'){currentScene=3; Village_init();}
    if(key=='4'){currentScene=4; Fair_init();}
    if(key==27) exit(0);

    if(currentScene==1) Urban_key(key);
    if(currentScene==2) River_key(key);
    if(currentScene==3) Village_key(key);
    if(currentScene==4) Fair_key(key);
}

void init(){
    glClearColor(0,0,0,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,800,0,600);
    glMatrixMode(GL_MODELVIEW);
}


int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800,600);
    glutCreateWindow("Urban to Rural Group Project");

    init();

    Urban_init();
    River_init();
    Village_init();
    Fair_init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0,timer,0);
    glutMainLoop();
    return 0;
}
