#include <windows.h>
#include <GL/glut.h>

float _move = 0.0f;
float _move1 = 0.0f;

void object1()
{
    glPushMatrix();
    glTranslatef(_move, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex2f(0.0f, 0.6f);
        glVertex2f(0.2f, 0.6f);
        glVertex2f(0.2f, 0.8f);
        glVertex2f(0.0f, 0.8f);
    glEnd();
    glPopMatrix();
}

void object2()
{
    glPushMatrix();
    glTranslatef(_move1, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glColor3f(1.0f, 1.0f, 0.0f);
        glVertex2f(0.8f, 0.2f);
        glVertex2f(1.0f, 0.2f);
        glVertex2f(1.0f, 0.4f);
        glVertex2f(0.8f, 0.4f);
    glEnd();
    glPopMatrix();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    object1();
    object2();

    glutSwapBuffers();
}

void update(int value)
{
    _move += 0.005f;
    _move1 -= 0.005f;

    if (_move > 1.0f)
        _move = -0.2f;

    if (_move1 < -1.0f)
        _move1 = 0.2f;

    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Two Boxes - Opposite Direction");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gluOrtho2D(0, 1, 0, 1);

    glutDisplayFunc(display);
    glutTimerFunc(20, update, 0);
    glutMainLoop();
    return 0;
}
