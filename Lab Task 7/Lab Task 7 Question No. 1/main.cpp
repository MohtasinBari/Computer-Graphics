#include <windows.h>   // for MS Windows (must be before the GL headers)
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>

// Global variables to handle scene transitions
bool  isDay     = true;    // start with day scene
float timeOfDay = 0.0f;    // 0.0 to 1.0 for each day or night

// Global variables for animation
float _move   = -1.5f;     // car translation
float _move1  = 0.0f;      // cloud translation
float _angle1 = 0.0f;      // wheel rotation

// ---------------- Basic shapes ----------------
// Objects become darker at night
void setColor(float r, float g, float b)
{
    float light = isDay ? 1.0f : 0.4f;
    glColor3f(r * light, g * light, b * light);
}

void circle(float radius, float xc, float yc)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < 100; i++) {
        float angle = 2.0f * 3.14159f * i / 100;
        glVertex2f(radius * cos(angle) + xc, radius * sin(angle) + yc);
    }
    glEnd();
}

void quad(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

// ---------------- Objects ----------------
// Sun and moon move from left to right in an arc
void sunOrMoon()
{
    float x = -0.85f + 1.7f * timeOfDay;
    float y = 0.1f + 0.7f * sin(3.14159f * timeOfDay);

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    if (isDay)
        glColor3f(1.0f, 0.85f, 0.0f);    // sun
    else
        glColor3f(0.95f, 0.95f, 0.85f);  // moon
    circle(0.12f, 0.0f, 0.0f);
    glPopMatrix();
}

void stars()
{
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(3.0f);
    glBegin(GL_POINTS);
        glVertex2f(-0.7f, 0.8f);   glVertex2f( 0.3f, 0.6f);
        glVertex2f(-0.1f, 0.3f);   glVertex2f( 0.6f, 0.9f);
        glVertex2f(-0.9f, 0.4f);   glVertex2f(-0.4f, 0.6f);
        glVertex2f( 0.1f, 0.85f);  glVertex2f( 0.8f, 0.5f);
        glVertex2f( 0.5f, 0.3f);   glVertex2f(-0.6f, 0.25f);
    glEnd();
}

void cloud()
{
    glPushMatrix();
    glTranslatef(_move1, 0.0f, 0.0f);
    setColor(1.0f, 1.0f, 1.0f);
    circle(0.08f, -0.55f, 0.70f);
    circle(0.11f, -0.45f, 0.73f);
    circle(0.08f, -0.34f, 0.70f);
    glPopMatrix();
}

void ground()
{
    setColor(0.3f, 0.7f, 0.2f);
    quad(-1.0f, -1.0f, 1.0f, -0.1f);
}

void road()
{
    setColor(0.3f, 0.3f, 0.3f);
    quad(-1.0f, -0.75f, 1.0f, -0.45f);

    setColor(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 7; i++) {
        float x = -0.95f + i * 0.3f;
        quad(x, -0.61f, x + 0.15f, -0.59f);
    }
}

void house()
{
    setColor(0.9f, 0.75f, 0.5f);       // wall
    quad(-0.25f, -0.3f, 0.25f, 0.05f);

    setColor(0.6f, 0.2f, 0.15f);       // roof
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.32f, 0.05f);
        glVertex2f( 0.32f, 0.05f);
        glVertex2f( 0.0f,  0.3f);
    glEnd();

    setColor(0.4f, 0.25f, 0.15f);      // door
    quad(-0.05f, -0.3f, 0.05f, -0.1f);

    if (isDay)
        glColor3f(0.6f, 0.8f, 0.95f);  // glass
    else
        glColor3f(1.0f, 0.9f, 0.3f);   // light is on at night
    quad(-0.19f, -0.17f, -0.09f, -0.07f);
    quad( 0.09f, -0.17f,  0.19f, -0.07f);
}

void tree(float x)
{
    setColor(0.45f, 0.28f, 0.15f);
    quad(x - 0.03f, -0.3f, x + 0.03f, -0.05f);
    setColor(0.1f, 0.5f, 0.2f);
    circle(0.11f, x - 0.07f, -0.02f);
    circle(0.11f, x + 0.07f, -0.02f);
    circle(0.12f, x, 0.08f);
}

void wheel(float x, float y)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(-_angle1, 0.0f, 0.0f, 1.0f);
    glColor3f(0.05f, 0.05f, 0.05f);
    circle(0.065f, 0.0f, 0.0f);
    setColor(0.8f, 0.8f, 0.8f);        // spokes show the rotation
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.055f, 0.0f);  glVertex2f(0.055f, 0.0f);
        glVertex2f(0.0f, -0.055f);  glVertex2f(0.0f, 0.055f);
    glEnd();
    glPopMatrix();
}

void car()
{
    glPushMatrix();
    glTranslatef(_move, -0.6f, 0.0f);

    setColor(0.9f, 0.15f, 0.15f);
    quad(0.0f, 0.0f, 0.45f, 0.12f);        // body
    quad(0.1f, 0.12f, 0.33f, 0.22f);       // top
    setColor(0.7f, 0.85f, 0.95f);
    quad(0.13f, 0.13f, 0.30f, 0.20f);      // glass

    wheel(0.1f, 0.0f);
    wheel(0.35f, 0.0f);
    glPopMatrix();
}

// Objects that appear in both day and night
void scenery()
{
    cloud();
    ground();
    tree(-0.65f);
    tree(0.65f);
    house();
    road();
    car();
}

// ---------------- Scenes ----------------
void renderDayScene()
{
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);  // light blue sky
    glClear(GL_COLOR_BUFFER_BIT);
    sunOrMoon();
    scenery();
}

void renderNightScene()
{
    glClearColor(0.0f, 0.0f, 0.2f, 1.0f);  // dark blue sky
    glClear(GL_COLOR_BUFFER_BIT);
    stars();
    sunOrMoon();
    scenery();
}

void display()
{
    if (isDay)
        renderDayScene();
    else
        renderNightScene();
    glutSwapBuffers();
}

// ---------------- Animations ----------------
// Changes day to night and night to day automatically
void timer(int value)
{
    timeOfDay += 0.002f;
    if (timeOfDay >= 1.0f) {
        timeOfDay = 0.0f;
        isDay = !isDay;
    }
    glutPostRedisplay();
    glutTimerFunc(20, timer, 0);
}

// Translation animation
void update(int value)
{
    _move += 0.01f;
    if (_move > 1.1f)
        _move = -1.5f;

    _move1 += 0.002f;
    if (_move1 > 1.6f)
        _move1 = -0.8f;

    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

// Rotation animation
void updateRotation(int value)
{
    _angle1 += 5.0f;
    if (_angle1 >= 360.0f)
        _angle1 -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(20, updateRotation, 0);
}

void init()
{
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);   // needed before translate and rotate
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Day and Night Simulation");

    init();
    glutDisplayFunc(display);
    glutTimerFunc(20, timer, 0);
    glutTimerFunc(20, update, 0);
    glutTimerFunc(20, updateRotation, 0);

    glutMainLoop();
    return 0;
}
