#include <windows.h>
#include <GL/glut.h>
void display() {
    glClear(GL_COLOR_BUFFER_BIT);


    glColor3f(0.78f, 0.20f, 0.15f);
    glBegin(GL_POLYGON);
        glVertex2f(0.05f, 0.20f);
        glVertex2f(0.15f, 0.10f);
        glVertex2f(0.85f, 0.10f);
        glVertex2f(0.90f, 0.20f);
    glEnd();


    glColor3f(0.08f, 0.22f, 0.40f);
    glBegin(GL_POLYGON);
        glVertex2f(0.05f, 0.20f);
        glVertex2f(0.90f, 0.20f);
        glVertex2f(0.98f, 0.40f);
        glVertex2f(0.70f, 0.35f);
        glVertex2f(0.05f, 0.35f);
    glEnd();


    glColor3f(0.55f, 0.55f, 0.55f);
    glBegin(GL_POLYGON);
        glVertex2f(0.05f, 0.35f);
        glVertex2f(0.75f, 0.35f);
        glVertex2f(0.75f, 0.50f);
        glVertex2f(0.05f, 0.50f);
    glEnd();

    glColor3f(0.82f, 0.24f, 0.20f);
    glBegin(GL_POLYGON);
        glVertex2f(0.20f, 0.50f);
        glVertex2f(0.50f, 0.50f);
        glVertex2f(0.50f, 0.65f);
        glVertex2f(0.20f, 0.65f);
    glEnd();


    glColor3f(0.25f, 0.60f, 0.70f);
    glBegin(GL_POLYGON);
        glVertex2f(0.50f, 0.50f);
        glVertex2f(0.60f, 0.50f);
        glVertex2f(0.60f, 0.62f);
        glVertex2f(0.50f, 0.62f);
    glEnd();


    glColor3f(0.95f, 0.88f, 0.78f);
    glBegin(GL_POLYGON);
        glVertex2f(0.20f, 0.65f);
        glVertex2f(0.45f, 0.65f);
        glVertex2f(0.48f, 0.73f);
        glVertex2f(0.17f, 0.73f);
    glEnd();


    glColor3f(0.30f, 0.75f, 0.85f);
    glBegin(GL_POLYGON);
        glVertex2f(0.18f, 0.69f);
        glVertex2f(0.47f, 0.69f);
        glVertex2f(0.48f, 0.73f);
        glVertex2f(0.17f, 0.73f);
    glEnd();


    glColor3f(0.95f, 0.65f, 0.20f);
    glBegin(GL_POLYGON);
        glVertex2f(0.40f, 0.65f);
        glVertex2f(0.48f, 0.65f);
        glVertex2f(0.48f, 0.82f);
        glVertex2f(0.40f, 0.82f);
    glEnd();


    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);

        glVertex2f(0.34f, 0.73f);
        glVertex2f(0.34f, 0.95f);

        glVertex2f(0.30f, 0.85f);
        glVertex2f(0.38f, 0.85f);

        glVertex2f(0.88f, 0.40f);
        glVertex2f(0.88f, 0.68f);

        glVertex2f(0.88f, 0.68f);
        glVertex2f(0.98f, 0.40f);
    glEnd();

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(700, 500);
    glutCreateWindow("Ship");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    gluOrtho2D(0.0, 1.0, 0.0, 1.0);

    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
