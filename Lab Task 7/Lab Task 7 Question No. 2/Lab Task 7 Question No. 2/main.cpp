
#include <windows.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>

float position1 = 0.0f;
float position2 = 0.0f;

float speed1 = 0.01f;
float speed2 = 0.01f;

float sunX = -0.8f;
float moonX = -0.8f;

int currentScene = 1;
bool automatic = true;

void circle(float x, float y, float radius)
{
    glBegin(GL_POLYGON);

    for (int i = 0; i < 360; i++)
    {
        float angle = i * 3.1416f / 180.0f;

        glVertex2f(
            x + radius * cos(angle),
            y + radius * sin(angle)
        );
    }

    glEnd();
}

void drawGround()
{
    glColor3f(0.1f, 0.6f, 0.1f);

    glBegin(GL_POLYGON);
    glVertex2f(-1.0f, -0.4f);
    glVertex2f(1.0f, -0.4f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();
}

void drawHouse()
{
    glColor3f(0.8f, 0.3f, 0.2f);

    glBegin(GL_POLYGON);
    glVertex2f(-0.7f, -0.4f);
    glVertex2f(-0.2f, -0.4f);
    glVertex2f(-0.2f, 0.1f);
    glVertex2f(-0.7f, 0.1f);
    glEnd();

    glColor3f(0.4f, 0.1f, 0.1f);

    glBegin(GL_TRIANGLES);
    glVertex2f(-0.75f, 0.1f);
    glVertex2f(-0.45f, 0.45f);
    glVertex2f(-0.15f, 0.1f);
    glEnd();

    glColor3f(0.2f, 0.3f, 0.8f);

    glBegin(GL_POLYGON);
    glVertex2f(-0.55f, -0.4f);
    glVertex2f(-0.35f, -0.4f);
    glVertex2f(-0.35f, -0.05f);
    glVertex2f(-0.55f, -0.05f);
    glEnd();
}

void drawTree()
{
    glColor3f(0.4f, 0.2f, 0.0f);

    glBegin(GL_POLYGON);
    glVertex2f(0.55f, -0.4f);
    glVertex2f(0.65f, -0.4f);
    glVertex2f(0.65f, 0.0f);
    glVertex2f(0.55f, 0.0f);
    glEnd();

    glColor3f(0.0f, 0.5f, 0.0f);

    circle(0.6f, 0.15f, 0.22f);
}

void drawCar(float x)
{
    glPushMatrix();
    glTranslatef(x, 0.0f, 0.0f);

    glColor3f(0.9f, 0.0f, 0.0f);

    glBegin(GL_POLYGON);
    glVertex2f(-0.25f, -0.55f);
    glVertex2f(0.25f, -0.55f);
    glVertex2f(0.2f, -0.35f);
    glVertex2f(-0.2f, -0.35f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);

    circle(-0.15f, -0.57f, 0.07f);
    circle(0.15f, -0.57f, 0.07f);

    glPopMatrix();
}

void scene1()
{
    glClearColor(0.4f, 0.8f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 0.8f, 0.0f);
    circle(sunX, 0.7f, 0.15f);

    drawGround();
    drawHouse();
    drawTree();
    drawCar(position1);
}

void scene2()
{
    glClearColor(0.02f, 0.02f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 1.0f, 1.0f);

    circle(-0.8f, 0.8f, 0.015f);
    circle(-0.5f, 0.65f, 0.015f);
    circle(-0.2f, 0.85f, 0.015f);
    circle(0.1f, 0.7f, 0.015f);
    circle(0.4f, 0.9f, 0.015f);
    circle(0.7f, 0.65f, 0.015f);
    circle(0.9f, 0.85f, 0.015f);

    glColor3f(0.9f, 0.9f, 0.7f);
    circle(moonX, 0.7f, 0.13f);

    drawGround();
    drawHouse();
    drawTree();
    drawCar(position2);
}

void display()
{
    if (currentScene == 1)
    {
        scene1();
    }
    else
    {
        scene2();
    }

    glutSwapBuffers();
}

void update1(int value)
{
    position1 += speed1;
    sunX += 0.002f;

    if (position1 > 1.2f)
        position1 = -1.2f;

    if (position1 < -1.2f)
        position1 = 1.2f;

    if (sunX > 1.2f)
        sunX = -1.2f;

    glutPostRedisplay();
    glutTimerFunc(20, update1, 0);
}

void update2(int value)
{
    position2 -= speed2;
    moonX += 0.002f;

    if (position2 < -1.2f)
        position2 = 1.2f;

    if (position2 > 1.2f)
        position2 = -1.2f;

    if (moonX > 1.2f)
        moonX = -1.2f;

    glutPostRedisplay();
    glutTimerFunc(20, update2, 0);
}

void autoSwitchTimer(int value)
{
    if (automatic)
    {
        currentScene = (currentScene == 1) ? 2 : 1;
        glutPostRedisplay();
    }

    glutTimerFunc(5000, autoSwitchTimer, 0);
}

void handleMouse(int button, int state, int x, int y)
{
    if (state == GLUT_DOWN)
    {
        if (button == GLUT_LEFT_BUTTON)
        {
            speed1 += 0.005f;
            speed2 = 0.0f;
        }

        if (button == GLUT_RIGHT_BUTTON)
        {
            speed1 -= 0.005f;
            speed2 = 0.01f;
        }
    }

    glutPostRedisplay();
}

void handleKeypress(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 'x':
        case 'X':
            currentScene = 1;
            break;

        case 'y':
        case 'Y':
            currentScene = 2;
            break;

        case 'a':
        case 'A':
            speed1 = 0.0f;
            speed2 = 0.0f;
            break;

        case 'w':
        case 'W':
            speed1 = 0.01f;
            speed2 = 0.01f;
            break;

        case 'm':
        case 'M':
            automatic = !automatic;
            break;

        case 27:
            exit(0);
    }

    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Day and Night Simulation");

    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutMouseFunc(handleMouse);

    glutTimerFunc(20, update1, 0);
    glutTimerFunc(20, update2, 0);
    glutTimerFunc(5000, autoSwitchTimer, 0);

    glutMainLoop();

    return 0;
}
