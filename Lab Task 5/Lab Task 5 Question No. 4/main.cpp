#include <windows.h>
#include <GL/glut.h>
#include <math.h>

float _angle = 0.0f;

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

void tower()
{
    glBegin(GL_QUADS);
        glColor3f(0.8f, 0.6f, 0.4f);
        glVertex2f(0.38f, 0.05f);
        glVertex2f(0.62f, 0.05f);
        glVertex2f(0.55f, 0.60f);
        glVertex2f(0.45f, 0.60f);

        glColor3f(0.4f, 0.2f, 0.1f);
        glVertex2f(0.47f, 0.05f);
        glVertex2f(0.53f, 0.05f);
        glVertex2f(0.53f, 0.17f);
        glVertex2f(0.47f, 0.17f);

        glColor3f(0.7f, 0.9f, 1.0f);
        glVertex2f(0.475f, 0.34f);
        glVertex2f(0.525f, 0.34f);
        glVertex2f(0.525f, 0.40f);
        glVertex2f(0.475f, 0.40f);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(0.7f, 0.1f, 0.1f);
        glVertex2f(0.43f, 0.60f);
        glVertex2f(0.57f, 0.60f);
        glVertex2f(0.50f, 0.70f);
    glEnd();
}

void blade()
{
    glBegin(GL_QUADS);
        glColor3f(0.2f, 0.4f, 0.8f);
        glVertex2f(0.505f, 0.68f);
        glVertex2f(0.580f, 0.68f);
        glVertex2f(0.580f, 0.95f);
        glVertex2f(0.505f, 0.95f);

        glColor3f(0.2f, 0.2f, 0.2f);
        glVertex2f(0.495f, 0.60f);
        glVertex2f(0.505f, 0.60f);
        glVertex2f(0.505f, 0.95f);
        glVertex2f(0.495f, 0.95f);
    glEnd();
}

void blades()
{
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        glTranslatef(0.50f, 0.60f, 0.0f);
        glRotatef(_angle + i * 90.0f, 0.0f, 0.0f, 1.0f);
        glTranslatef(-0.50f, -0.60f, 0.0f);
        blade();
        glPopMatrix();
    }

    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(0.50f, 0.60f, 0.025f);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    tower();
    blades();

    glutSwapBuffers();
}

void update(int value)
{
    _angle += 2.0f;

    if (_angle >= 360.0f)
        _angle -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Windmill with Rotating Blades");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    gluOrtho2D(0, 1, 0, 1);

    glutDisplayFunc(display);
    glutTimerFunc(20, update, 0);
    glutMainLoop();
    return 0;
}
