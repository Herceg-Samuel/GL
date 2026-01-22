#include <glad/glad.h>
#include <GLFW/glfw3.h>

float angle = 0.0f;
bool fixedPointMode = true; // Set to 'false' for Origin rotation

void drawTriangle() {
    glBegin(GL_TRIANGLES);
        glColor3f(1.0f, 0.0f, 0.0f); glVertex2f(-0.2f, -0.2f);
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f(0.2f, -0.2f);
        glColor3f(0.0f, 0.0f, 1.0f); glVertex2f(0.0f, 0.2f);
    glEnd();
}

int main() {
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(800, 600, "Triangle Rotation", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        glLoadIdentity();

        if (fixedPointMode) {
            // Rotate about fixed point (0.5, 0.5)
            glTranslatef(0.5f, 0.5f, 0.0f);    // Step 3: Translate back
            glRotatef(angle, 0.0f, 0.0f, 1.0f); // Step 2: Rotate
            glTranslatef(-0.5f, -0.5f, 0.0f);  // Step 1: Translate to origin
        } else {
            // Rotate about the origin (0, 0)
            glRotatef(angle, 0.0f, 0.0f, 1.0f);
        }

        drawTriangle();
        angle += 0.5f; // Speed of rotation

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}