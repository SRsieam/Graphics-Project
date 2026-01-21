#define GLUT_DISABLE_ATEXIT_HACK
#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

// ============================================================
// RIVER SCENE STATE VARIABLES
// ============================================================
static float boatXR = -300.0f, boatYR = 0.0f;
static float sunXR = 100.0f, sunYR = 500.0f; // Sun is now static
static float waveOffsetR = 0.0f;
static float birdXR = -100.0f;
static float carXR = -150.0f;
static float lilyOffset = 0.0f;
static float cloudOffset = 0.0f; // Added for moving clouds

// NEW: Aeroplane Variable
static float planeXR = 900.0f;

// Toggle States
static bool r_isNight = false;
static bool r_isRaining = false;
static float r_speed = 1.0f;

struct RRain { float x, y, s; };
static RRain r_drops[200];

// ============================================================
// BASIC SHAPES
// ============================================================
static void drawCircleR(float x, float y, float r, int segments = 50) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= segments; i++) {
        float t = i * 2.0f * 3.1416f / segments;
        glVertex2f(x + r * cos(t), y + r * sin(t));
    }
    glEnd();
}

static void drawRectR(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

// ============================================================
// COMPONENT DRAWING FUNCTIONS
// ============================================================

static void drawCloud(float x, float y) {
    glColor3f(1.0f, 1.0f, 1.0f);
    if (r_isRaining) glColor3f(0.7f, 0.7f, 0.7f); // Darker clouds during rain
    drawCircleR(x, y, 20);
    drawCircleR(x + 15, y + 5, 18);
    drawCircleR(x + 15, y - 5, 18);
    drawCircleR(x + 30, y, 20);
}

// NEW: Aeroplane Drawing Function
static void drawAeroplane() {
    glPushMatrix();
    glTranslatef(planeXR, 480, 0); // Position in sky

    // Fuselage (Body)
    glColor3f(0.9, 0.9, 0.9); // White
    drawRectR(0, 10, 80, 25);
    // Nose
    drawCircleR(5, 17.5, 8);

    // Tail Fin
    glColor3f(0.8, 0.1, 0.1); // Red Tail
    glBegin(GL_TRIANGLES);
    glVertex2f(70, 25); glVertex2f(90, 45); glVertex2f(80, 25);
    glEnd();

    // Main Wing
    glColor3f(0.7, 0.7, 0.7); // Grey Wing
    glBegin(GL_TRIANGLES);
    glVertex2f(30, 15); glVertex2f(45, 15); glVertex2f(25, -10);
    glEnd();

    // Windows
    glColor3f(0.6, 0.8, 1.0);
    for(int i=15; i<65; i+=12) {
        drawCircleR(i, 20, 3);
    }

    glPopMatrix();
}

static void drawRiverEnvironment() {
    // SKY GRADIENT
    glBegin(GL_QUADS);
    if (r_isNight) {
        glColor3f(0.01, 0.01, 0.1); glVertex2f(0, 600); glVertex2f(800, 600);
        glColor3f(0.05, 0.05, 0.2); glVertex2f(800, 220); glVertex2f(0, 220);
    } else if (r_isRaining) {
        glColor3f(0.3, 0.3, 0.35); glVertex2f(0, 600); glVertex2f(800, 600);
        glColor3f(0.5, 0.5, 0.55); glVertex2f(800, 220); glVertex2f(0, 220);
    } else {
        glColor3f(0.5, 0.8, 1.0); glVertex2f(0, 600); glVertex2f(800, 600);
        glColor3f(0.8, 0.9, 1.0); glVertex2f(800, 220); glVertex2f(0, 220);
    }
    glEnd();

    // STARS (Only at Night)
    if (r_isNight && !r_isRaining) {
        glColor3f(1, 1, 1);
        glBegin(GL_POINTS);
        for (int i = 0; i < 50; i++) {
            glVertex2f((i * 131) % 800, 250 + (i * 73) % 350);
        }
        glEnd();
    }

    // SUN / MOON (Removed Sun when Raining)
    if (r_isNight) {
        glColor3f(0.9, 0.9, 0.8);
        drawCircleR(700, 520, 25);
    } else if (!r_isRaining) { // Only show sun if NOT raining
        glColor3f(1, 0.8, 0);
        drawCircleR(sunXR, sunYR, 35);
    }

    // CLOUDS
    if (!r_isNight) {
        drawCloud(100 + cloudOffset, 550);
        drawCloud(300 + cloudOffset, 530);
        drawCloud(500 + cloudOffset, 560);
        drawCloud(700 + cloudOffset, 540);
    }

    // WATER
    if (r_isNight) glColor3f(0, 0.1, 0.3);
    else if (r_isRaining) glColor3f(0.2, 0.3, 0.4);
    else glColor3f(0, 0.4, 0.8);
    drawRectR(0, 0, 800, 220);

    // ROCKS NEAR BANK
    glColor3f(0.4, 0.4, 0.4);
    drawCircleR(50, 20, 15);
    drawCircleR(80, 15, 10);
    drawCircleR(720, 25, 18);
}

static void drawBoatWithFlag() {
    glPushMatrix();
    glTranslatef(boatXR, 120 + boatYR, 0);

    // BOAT BODY
    glColor3f(0.4, 0.2, 0.1);
    glBegin(GL_POLYGON);
    glVertex2f(0, 30); glVertex2f(30, 0);
    glVertex2f(170, 0); glVertex2f(200, 30);
    glEnd();

    // SHELTER (Chai)
    glColor3f(0.3, 0.15, 0.05);
    drawRectR(60, 30, 140, 70);

    // FISHERMAN SILHOUETTE
    glColor3f(0.1, 0.1, 0.1);
    drawCircleR(40, 45, 8); // Head
    drawRectR(32, 30, 48, 40); // Body

    // FLAG POLE
    glColor3f(0, 0, 0);
    drawRectR(140, 70, 143, 130);

    // BANGLADESHI FLAG
    glColor3f(0.0, 0.4, 0.2); // Green
    drawRectR(143, 105, 183, 130);
    glColor3f(1.0, 0.0, 0.0); // Red Circle
    drawCircleR(163, 117.5, 8);

    glPopMatrix();
}

static void drawLilies() {
    for (int i = 0; i < 5; i++) {
        float x = 100 + i * 150 + lilyOffset;
        if (x > 800) x -= 800;
        glColor3f(0.1, 0.5, 0.1);
        drawCircleR(x, 40 + (i % 2) * 20, 10); // Leaf
        glColor3f(1, 0.7, 0.8);
        drawCircleR(x, 45 + (i % 2) * 20, 5);  // Flower
    }
}

static void drawBridge() {
    // PILLARS (Drawn AFTER boat for layering)
    glColor3f(0.3, 0.3, 0.3);
    for (int i = 100; i <= 700; i += 200) {
        drawRectR(i, 0, i + 40, 320);
    }

    // BRIDGE DECK
    glColor3f(0.4, 0.4, 0.4);
    drawRectR(0, 320, 800, 360);

    // RAIL
    glColor3f(0.7, 0.7, 0.7);
    drawRectR(0, 360, 800, 370);
    for (int i = 0; i < 800; i += 50) {
        drawRectR(i, 360, i + 5, 390);
    }
    drawRectR(0, 390, 800, 395);
}

static void drawCar() {
    glPushMatrix();
    glTranslatef(carXR, 365, 0);
    // Body
    glColor3f(0.8, 0.1, 0.1);
    drawRectR(0, 10, 80, 35);
    drawRectR(15, 35, 65, 55);
    // Windows
    glColor3f(0.7, 0.9, 1.0);
    drawRectR(20, 38, 40, 50);
    drawRectR(45, 38, 60, 50);
    // Wheels
    glColor3f(0, 0, 0);
    drawCircleR(20, 10, 8);
    drawCircleR(60, 10, 8);
    glPopMatrix();
}

static void drawRainR() {
    if (!r_isRaining) return;
    glColor4f(0.8, 0.8, 1.0, 0.6);
    glBegin(GL_LINES);
    for (int i = 0; i < 200; i++) {
        glVertex2f(r_drops[i].x, r_drops[i].y);
        glVertex2f(r_drops[i].x - 2, r_drops[i].y - 10);
    }
    glEnd();
}

// ============================================================
// MAIN INTERFACE FUNCTIONS
// ============================================================

void River_init() {
    boatXR = -300; sunXR = 100; birdXR = -100; carXR = -150;
    planeXR = 900; // Reset Plane
    r_isNight = false; r_isRaining = false; r_speed = 1.0f;
    cloudOffset = 0.0f;
    for (int i = 0; i < 200; i++) {
        r_drops[i].x = rand() % 800;
        r_drops[i].y = rand() % 600;
        r_drops[i].s = 5 + rand() % 5;
    }
}

void River_update() {
    float s = r_speed;
    boatXR += 1.2f * s;
    if (boatXR > 900) boatXR = -300;
    boatYR = 3.0f * sin(boatXR * 0.05f); // Bobbing effect

    carXR += 2.5f * s;
    if (carXR > 900) carXR = -150;

    birdXR += 1.5f * s;
    if (birdXR > 900) birdXR = -100;

    // Plane moves Right to Left
    planeXR -= 2.0f * s;
    if (planeXR < -150) planeXR = 950;

    // sunXR += 0.1f * s; // Removed to make sun static

    cloudOffset += 0.5f * s;
    if (cloudOffset > 800) cloudOffset = -800;

    lilyOffset += 0.3f * s;
    waveOffsetR += 0.5f * s;

    if (r_isRaining) {
        for (int i = 0; i < 200; i++) {
            r_drops[i].y -= r_drops[i].s * s;
            if (r_drops[i].y < 0) r_drops[i].y = 600;
        }
    }
}

void River_draw() {
    drawRiverEnvironment();
    drawLilies();

    // NEW: Draw Plane (Behind bridge, in front of clouds)
    drawAeroplane();

    // LAYER: Boat is drawn BEFORE bridge pillars
    drawBoatWithFlag();

    drawBridge();
    drawCar();

    // WAVES (Top layer of water)
    glColor3f(0.0, 0.6, 1.0);
    glBegin(GL_LINES);
    for (int y = 30; y < 200; y += 40) {
        for (int x = -50; x < 850; x += 60) {
            float shift = sin(waveOffsetR + x) * 5;
            glVertex2f(x + shift, y);
            glVertex2f(x + 30 + shift, y);
        }
    }
    glEnd();

    // BIRDS (M-Shape)
    glColor3f(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(birdXR, 520); glVertex2f(birdXR + 15, 510);
    glVertex2f(birdXR + 15, 510); glVertex2f(birdXR + 30, 520);
    glEnd();

    drawRainR();
    glFlush();
}

void River_key(unsigned char key) {
    if (key == 'n' || key == 'N') r_isNight = !r_isNight;
    if (key == 'r' || key == 'R') r_isRaining = !r_isRaining;
    if (key == '+') r_speed += 0.2f;
    if (key == '-' && r_speed > 0.2f) r_speed -= 0.2f;
}
