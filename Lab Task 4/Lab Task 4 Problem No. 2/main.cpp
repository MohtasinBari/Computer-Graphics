#include <windows.h>
#include <GL/glut.h>
void display() {
    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.2f, 0.65f, 0.25f);
    glBegin(GL_POLYGON);
        glVertex2f(0.0f, 0.0f);
        glVertex2f(0.0f, 0.25f);
        glVertex2f(0.2f, 0.45f);
        glVertex2f(0.5f, 0.55f);
        glVertex2f(0.85f, 0.35f);
        glVertex2f(1.0f, 0.25f);
        glVertex2f(1.0f, 0.0f);
    glEnd();

    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_QUADS);
        glVertex2f(0.49f, 0.55f);
        glVertex2f(0.51f, 0.55f);
        glVertex2f(0.51f, 0.68f);
        glVertex2f(0.49f, 0.68f);
    glEnd();

    glColor3f(0.15f, 0.7f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(0.42f, 0.68f);
        glVertex2f(0.58f, 0.68f);
        glVertex2f(0.55f, 0.82f);
        glVertex2f(0.45f, 0.82f);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
        glVertex2f(0.1f, 0.8f);
        glVertex2f(0.28f, 0.8f);
        glVertex2f(0.25f, 0.92f);
        glVertex2f(0.13f, 0.92f);
    glEnd();

    glFlush();
}

void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1.0, 0.0, 1.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Landscape");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
