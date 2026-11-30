#include <windows.h>
#include <GL/glut.h>
#include <math.h>

float _angle = 0.0f;
float _move = 0.0f;
void drawCircle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        float pi = 3.1416f;
        float A = (i * 2 * pi) / 200;
        glVertex2f(cx + r * cos(A), cy + r * sin(A));
    }
    glEnd();
}

void carBody()
{
    glBegin(GL_POLYGON);
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex2f(0.10f, 0.30f);
        glVertex2f(0.90f, 0.30f);
        glVertex2f(0.90f, 0.43f);
        glVertex2f(0.82f, 0.48f);
        glVertex2f(0.10f, 0.48f);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0.8f, 0.0f, 0.0f);
        glVertex2f(0.25f, 0.48f);
        glVertex2f(0.74f, 0.48f);
        glVertex2f(0.62f, 0.65f);
        glVertex2f(0.35f, 0.65f);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0.7f, 0.9f, 1.0f);
        glVertex2f(0.29f, 0.50f);
        glVertex2f(0.47f, 0.50f);
        glVertex2f(0.47f, 0.62f);
        glVertex2f(0.37f, 0.62f);

        glVertex2f(0.50f, 0.50f);
        glVertex2f(0.69f, 0.50f);
        glVertex2f(0.61f, 0.62f);
        glVertex2f(0.50f, 0.62f);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 0.0f);
        glVertex2f(0.86f, 0.38f);
        glVertex2f(0.90f, 0.38f);
        glVertex2f(0.90f, 0.42f);
        glVertex2f(0.86f, 0.42f);
    glEnd();
}

void wheel(float cx, float cy)
{
    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    glRotatef(_angle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-cx, -cy, 0.0f);

    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(cx, cy, 0.09f);

    glColor3f(0.8f, 0.8f, 0.8f);
    drawCircle(cx, cy, 0.06f);

    glLineWidth(4.0f);
    glBegin(GL_LINES);
        glColor3f(0.2f, 0.2f, 0.2f);
        glVertex2f(cx - 0.06f, cy);
        glVertex2f(cx + 0.06f, cy);
        glVertex2f(cx, cy - 0.06f);
        glVertex2f(cx, cy + 0.06f);
        glVertex2f(cx - 0.0424f, cy - 0.0424f);
        glVertex2f(cx + 0.0424f, cy + 0.0424f);
        glVertex2f(cx - 0.0424f, cy + 0.0424f);
        glVertex2f(cx + 0.0424f, cy - 0.0424f);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(cx, cy, 0.015f);

    glPopMatrix();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(_move, 0.0f, 0.0f);
    carBody();
    wheel(0.27f, 0.30f);
    wheel(0.73f, 0.30f);
    glPopMatrix();

    glutSwapBuffers();
}

void update(int value)
{
    _move += 0.005f;

    if (_move > 0.9f)
        _move = -0.9f;

    _angle -= 3.18f;

    if (_angle <= -360.0f)
        _angle += 360.0f;

    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Car Moving");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    gluOrtho2D(0, 1, 0, 1);

    glutDisplayFunc(display);
    glutTimerFunc(20, update, 0);
    glutMainLoop();
    return 0;
}
