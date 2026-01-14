from OpenGL.GL import *
from OpenGL.GLUT import *
from OpenGL.GLU import *

def display():
    glClear(GL_COLOR_BUFFER_BIT)

    glBegin(GL_TRIANGLES)
    glColor3f(1.0, 0.0, 0.0)   # Red
    glVertex2f(-0.5, -0.5)

    glColor3f(0.0, 1.0, 0.0)   # Green
    glVertex2f(0.5, -0.5)

    glColor3f(0.0, 0.0, 1.0)   # Blue
    glVertex2f(0.0, 0.5)
    glEnd()

    glFlush()

    # Hint for assignment: Use glBegin(GL_QUADS) for quadrilaterals


def main():
    glutInit()
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB)
    glutInitWindowSize(600, 600)
    glutCreateWindow(b"Your Roll number")

    glClearColor(0.0, 0.0, 0.0, 1.0)
    glutDisplayFunc(display)
    glutMainLoop()

if __name__ == "__main__":
    main()
