#include <windows.h>
#include <GL/glut.h>

void display1();
void display2();
void display3();
void display4();

void showDisplay1(int a)
{
    glutDisplayFunc(display1);
    glutPostRedisplay();
}

void showDisplay2(int a)
{
    glutDisplayFunc(display2);
    glutPostRedisplay();
}

void showDisplay3(int a)
{
    glutDisplayFunc(display3);
    glutPostRedisplay();
}

void showDisplay4(int a)
{
    glutDisplayFunc(display4);
    glutPostRedisplay();
}

void drawShapes1()
{
    glBegin(GL_POLYGON);
        glColor3f(1.0f, 1.0f, 1.0f);
        glVertex2f(-0.8f, 0.2f);
        glVertex2f(-0.2f, 0.2f);
        glVertex2f(-0.2f, 0.8f);
        glVertex2f(-0.8f, 0.8f);
    glEnd();
}

void drawShapes2()
{
    glBegin(GL_POLYGON);
        glColor3f(1.0f, 1.0f, 0.0f);
        glVertex2f(0.2f, 0.2f);
        glVertex2f(0.8f, 0.2f);
        glVertex2f(0.5f, 0.8f);
    glEnd();
}

void drawShapes3()
{
    glBegin(GL_POLYGON);
        glColor3f(0.0f, 1.0f, 0.0f);
        glVertex2f(-0.9f, -0.7f);
        glVertex2f(-0.1f, -0.7f);
        glVertex2f(-0.1f, -0.3f);
        glVertex2f(-0.9f, -0.3f);
    glEnd();
}

void drawShapes4()
{
    glBegin(GL_POLYGON);
        glColor3f(0.1f, 1.0f, 0.0f);
        glVertex2f(0.5f, -0.8f);
        glVertex2f(0.8f, -0.5f);
        glVertex2f(0.5f, -0.2f);
        glVertex2f(0.2f, -0.5f);
    glEnd();
}

void display1()
{
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawShapes1();
    glFlush();
    glutTimerFunc(500, showDisplay2, 0);
}

void display2()
{
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawShapes2();
    glFlush();
    glutTimerFunc(500, showDisplay3, 0);
}

void display3()
{
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawShapes3();
    glFlush();
    glutTimerFunc(500, showDisplay4, 0);
}

void display4()
{
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawShapes4();
    glFlush();
    glutTimerFunc(500, showDisplay1, 0);
}
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(320, 320);
    glutCreateWindow("Animation Of 4 Objects");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);

    glutDisplayFunc(display1);
    glutMainLoop();
    return 0;
}
