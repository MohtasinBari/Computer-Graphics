#include <windows.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>

bool paused = false, showPath = true, moveStars = true;
float speed = 1.0f;
float rocketX = -400, rocketY = -200;
float planetAngle = 0, sunAngle = 0, starX = 0;

int winW = 1000, winH = 600;
const float PI = 3.14159265f;

void circle(float cx, float cy, float r) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 60; i++) {
        float a = 2 * PI * i / 60;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void orbit(float r) {
    glColor3f(0.35f, 0.35f, 0.45f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 100; i++) {
        float a = 2 * PI * i / 100;
        glVertex2f(r * cosf(a), r * sinf(a));
    }
    glEnd();
}

void drawStars() {
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(2);
    glBegin(GL_POINTS);
    for (int i = 0; i < 150; i++) {
        float baseX = (float)((i * 137) % 1000);
        float y = (float)((i * 211) % 600) - 300;
        float x = fmodf(baseX + starX + 1000, 1000) - 500;
        glVertex2f(x, y);
    }
    glEnd();
}

void flames(float inner, float outer, int count) {
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < count; i++) {
        float a = 2 * PI * i / count;
        float len = outer + 6 * sinf(sunAngle * 0.1f + i * 2);
        glVertex2f(inner * cosf(a - 0.2f), inner * sinf(a - 0.2f));
        glVertex2f(len * cosf(a), len * sinf(a));
        glVertex2f(inner * cosf(a + 0.2f), inner * sinf(a + 0.2f));
    }
    glEnd();
}

void drawSun() {
    glPushMatrix();
    glRotatef(sunAngle * 0.3f, 0, 0, 1);
    glColor3f(1.0f, 0.35f, 0.0f);
    flames(40, 68, 16);
    glRotatef(11, 0, 0, 1);
    glColor3f(1.0f, 0.6f, 0.0f);
    flames(38, 56, 16);
    glPopMatrix();

    glColor3f(1.0f, 0.85f, 0.1f);
    circle(0, 0, 42);
}

void drawPlanet(float dist, float size, float rate, float r, float g, float b) {
    glPushMatrix();
    glRotatef(planetAngle * rate, 0, 0, 1);       // orbit around the sun
    glTranslatef(dist, 0, 0);
    glRotatef(planetAngle * 4, 0, 0, 1);          // spin on own axis
    glColor3f(r, g, b);
    circle(0, 0, size);
    glColor3f(r * 0.6f, g * 0.6f, b * 0.6f);
    circle(size * 0.45f, 0, size * 0.3f);         // spot that shows the spin
    glPopMatrix();
}

void drawRocket() {
    glPushMatrix();
    glTranslatef(rocketX, rocketY, 0);

    // flame
    float f = 18 + 6 * sinf(sunAngle * 0.4f);
    glColor3f(1.0f, 0.5f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-8, -25);
    glVertex2f(8, -25);
    glVertex2f(0, -25 - f);
    glEnd();

    // body
    glColor3f(0.85f, 0.85f, 0.9f);
    glBegin(GL_QUADS);
    glVertex2f(-12, -25);
    glVertex2f(12, -25);
    glVertex2f(12, 25);
    glVertex2f(-12, 25);
    glEnd();

    // nose and fins
    glColor3f(0.85f, 0.1f, 0.1f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-12, 25);
    glVertex2f(12, 25);
    glVertex2f(0, 48);
    glVertex2f(-12, -5);
    glVertex2f(-24, -28);
    glVertex2f(-12, -25);
    glVertex2f(12, -5);
    glVertex2f(24, -28);
    glVertex2f(12, -25);
    glEnd();

    glColor3f(0.2f, 0.5f, 0.9f);
    circle(0, 8, 6);
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawStars();
    if (showPath) {
        orbit(100);
        orbit(165);
        orbit(240);
    }
    drawSun();
    drawPlanet(100, 10, 1.6f, 0.7f, 0.7f, 0.7f);
    drawPlanet(165, 18, 1.0f, 0.2f, 0.5f, 1.0f);
    drawPlanet(240, 24, 0.6f, 0.9f, 0.4f, 0.2f);
    drawRocket();

    glutSwapBuffers();
}

void update(int value) {
    if (!paused) {
        planetAngle += 0.5f * speed;
        sunAngle    += 2.0f * speed;
        rocketY     += 2.0f * speed;
        if (rocketY > 300) rocketY = -300;
        if (moveStars) {
            starX -= 1.0f * speed;
            if (starX < -1000) starX = 0;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case ' ':           paused = !paused; break;
        case '+': case '=': if (speed < 5.0f) speed += 0.25f; break;
        case '-':           if (speed > 0.25f) speed -= 0.25f; break;
        case 'p': case 'P': showPath = !showPath; break;
        case 's': case 'S': moveStars = !moveStars; break;
        case 'r': case 'R':
            paused = false; showPath = true; moveStars = true;
            speed = 1.0f;
            rocketX = -400; rocketY = -200;
            planetAngle = 0; sunAngle = 0; starX = 0;
            break;
        case 27:            exit(0);
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (state != GLUT_DOWN) return;
    if (button == GLUT_LEFT_BUTTON) {      // move rocket to the clicked point
        rocketX = x * 1000.0f / winW - 500;
        rocketY = 300 - y * 600.0f / winH;
    } else if (button == GLUT_RIGHT_BUTTON) {
        paused = !paused;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    winW = w;
    winH = h > 0 ? h : 1;
    glViewport(0, 0, winW, winH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-500, 500, -300, 300);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Scene 3 - Space");
    glClearColor(0.02f, 0.02f, 0.08f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
    return 0;
}