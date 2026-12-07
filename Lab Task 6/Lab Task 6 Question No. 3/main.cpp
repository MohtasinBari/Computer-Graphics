#include <windows.h>
#include <GL/glut.h>

GLfloat shapes1X = 0.0f;
GLfloat shapes2X = 0.0f;
GLfloat shapes3Y = 0.0f;
GLfloat shapes4Y = 0.0f;

GLfloat shapes1Speed = -0.01f;
GLfloat shapes2Speed =  0.01f;
GLfloat shapes3Speed =  0.01f;
GLfloat shapes4Speed = -0.01f;

void Shapes1()
{
    glPushMatrix();
    glTranslatef(shapes1X, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(-0.8f, 0.2f);
    glVertex2f(-0.2f, 0.2f);
    glVertex2f(-0.2f, 0.8f);
    glVertex2f(-0.8f, 0.8f);
    glEnd();
    glPopMatrix();
}

void Shapes2()
{
    glPushMatrix();
    glTranslatef(shapes2X, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex2f(0.2f, 0.2f);
    glVertex2f(0.8f, 0.2f);
    glVertex2f(0.5f, 0.8f);
    glEnd();
    glPopMatrix();
}

void Shapes3()
{
    glPushMatrix();
    glTranslatef(0.0f, shapes3Y, 0.0f);
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex2f(-0.9f, -0.7f);
    glVertex2f(-0.1f, -0.7f);
    glVertex2f(-0.1f, -0.3f);
    glVertex2f(-0.9f, -0.3f);
    glEnd();
    glPopMatrix();
}

void Shapes4()
{
    glPushMatrix();
    glTranslatef(0.0f, shapes4Y, 0.0f);
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.5f, 0.0f);
    glVertex2f(0.5f, -0.8f);
    glVertex2f(0.8f, -0.5f);
    glVertex2f(0.5f, -0.2f);
    glVertex2f(0.2f, -0.5f);
    glEnd();
    glPopMatrix();
}

void display()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    Shapes1();
    Shapes2();
    Shapes3();
    Shapes4();

    glutSwapBuffers();
}

void update(int value)
{
    shapes1X += shapes1Speed;
    shapes2X += shapes2Speed;
    shapes3Y += shapes3Speed;
    shapes4Y += shapes4Speed;


    if (shapes1X < -0.15f || shapes1X > 0.0f)
    shapes1Speed = -shapes1Speed;
    if (shapes2X >  0.15f || shapes2X < 0.0f)
    shapes2Speed = -shapes2Speed;
    if (shapes3Y >  0.15f || shapes3Y < 0.0f)
    shapes3Speed = -shapes3Speed;
    if (shapes4Y < -0.15f || shapes4Y > 0.0f)
    shapes4Speed = -shapes4Speed;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("4 Objects Movement");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);

    glutDisplayFunc(display);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
