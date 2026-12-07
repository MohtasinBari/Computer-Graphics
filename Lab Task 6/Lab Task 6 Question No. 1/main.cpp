#include <windows.h>
#include <GL/glut.h>

void display1();
void display2();

void showDisplay2(int a)
{
    glutDisplayFunc(display2);
    glutPostRedisplay();
}

void showDisplay1(int a)
{
    glutDisplayFunc(display1);
    glutPostRedisplay();
}

void display1()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_POLYGON);
        glColor3f(1.0f, 0.0f, 0.0f);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f( 1.0f, -1.0f);
        glVertex2f( 1.0f,  1.0f);
        glVertex2f(-1.0f,  1.0f);
    glEnd();

    glFlush();
    glutTimerFunc(500, showDisplay2, 0);
}

void display2()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glBegin(GL_POLYGON);
        glColor3f(0.0f, 0.0f, 1.0f);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f( 1.0f, -1.0f);
        glVertex2f( 1.0f,  1.0f);
        glVertex2f(-1.0f,  1.0f);
    glEnd();

    glFlush();
    glutTimerFunc(500, showDisplay1, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(320, 320);
    glutCreateWindow("Animation Of Background Color");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);

    glutDisplayFunc(display1);
    glutMainLoop();
    return 0;
}
