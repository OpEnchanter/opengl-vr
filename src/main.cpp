#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

glm::vec2 mouseDelta = glm::vec2(0.0f, 0.0f);

void cursorPosCallback(GLFWwindow *window, double xpos, double ypos) {
    static double lastX = 400.0f;
    static double lastY = 300.0f;

    mouseDelta.x = xpos-lastX;
    mouseDelta.y = ypos-lastY;

    lastX = xpos;
    lastY = ypos;
}

void updateCamera(GLFWwindow *window, glm::vec3 *camPos, glm::vec2 *camRotation, glm::vec3 *camForward) {
    if(glfwGetKey(window, GLFW_KEY_ESCAPE))
        glfwSetWindowShouldClose(window, GLFW_TRUE);

    if(glfwGetKey(window, GLFW_KEY_W)) {
        camPos->x += camForward->x * 0.01f;
        camPos->y += camForward->y * 0.01f;
        camPos->z += camForward->z * 0.01f;
    }
    
    if(glfwGetKey(window, GLFW_KEY_S)) {
        camPos->x += camForward->x * -0.01f;
        camPos->y += camForward->y * -0.01f;
        camPos->z += camForward->z * -0.01f;
    }

    if(glfwGetKey(window, GLFW_KEY_A)) {
        glm::vec3 cross = glm::normalize(glm::cross(*camForward, glm::vec3(0.0f, 1.0f, 0.0f)));
        camPos->x += cross.x * -0.01f;
        camPos->y += cross.y * -0.01f;
        camPos->z += cross.z * -0.01f;
    }
    
    if(glfwGetKey(window, GLFW_KEY_D)) {
        glm::vec3 cross = glm::normalize(glm::cross(*camForward, glm::vec3(0.0f, 1.0f, 0.0f)));
        camPos->x += cross.x * 0.01f;
        camPos->y += cross.y * 0.01f;
        camPos->z += cross.z * 0.01f;
    }

    if(glfwGetKey(window, GLFW_KEY_SPACE)) {
        camPos->y += 0.01f;
    }

    if(glfwGetKey(window, GLFW_KEY_LEFT_CONTROL)) {
        camPos->y -= 0.01f;
    }

    if(mouseDelta.x != 0) {
        camRotation->y += mouseDelta.x * 0.001f;
    }

    if(mouseDelta.y != 0) {
        camRotation->x += mouseDelta.y * -0.001f;
    }
}

char* readFile(char* fn) {
    std::ifstream file(fn, std::ios::in | std::ios::binary | std::ios::ate);
    if (file.is_open()) {
        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);

        char *buf = new char[size + 1];

        if (file.read(buf, size)) {
            buf[size] = '\0';
            std::cout << fn << " loaded " << size << " bytes" << std::endl;
        }

        file.close();

        return buf;
    }
}

int main(int argc, char** argv) {

    // Init GLFW and glad and create a window
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);

    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Window", NULL, NULL);
    if (window == NULL) {
        std::cout << "GLFW Window init failed." << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Read vertex.glsl and compile vertex shader
    static char *vertexShaderSource = readFile("vertex.glsl");
    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // Read fragment.glsl and compile fragment shader
    static char *fragmentShaderSource = readFile("fragment.glsl");
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Link both of the shaders in a shaderProgram
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Load some vertices
    float vertices[] = {
        -0.5f, -0.5f, 0.5f,
        0.5f, -0.5f, 0.5f,
        0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,

        -0.5f, -0.5f, -0.5f,
        0.5f, -0.5f, -0.5f,
        0.5f, 0.5f, -0.5f,
        -0.5f, 0.5f, -0.5f,
    };  

    unsigned int indices[] = {
        0, 1, 2,
        0, 2, 3,

        4, 5, 6,
        4, 6, 7,

        0, 5, 4,
        0, 5, 1,

        0, 3, 4,
        3, 4, 7,

        1, 2, 5,
        2, 6, 5,

        2, 3, 6,
        6, 7, 3
    };

    // Create VBO, VAO, and EBO
    unsigned int VBO;
    glGenBuffers(1, &VBO);

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    unsigned int EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), &indices, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);

    // Tell OpenGL how vertex data is formatted
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Camera matricies
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, 0.0f, 5.0f));
    model = glm::rotate(model, glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0));
    model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));

    glm::vec3 camPos = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec2 camRotation = glm::vec2(0.0f, 90.0f);
    glm::vec3 camForward = glm::vec3(cos(camRotation.x) * cos(camRotation.y), cos(camRotation.x) * sin(camRotation.y), sin(camRotation.x));
    glm::vec3 camTarget = camPos + glm::vec3(cos(camRotation.x) * cos(camRotation.y), sin(camRotation.x), cos(camRotation.x) * sin(camRotation.y));
    glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 view = glm::lookAt(camPos, camTarget, camUp);

    glm::mat4 projection = glm::perspective(glm::radians(60.0f), 800.0f / 600.0f, 0.1f, 100.0f);

    GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
    GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
    GLint projectionLoc = glGetUniformLocation(shaderProgram, "projection");

    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        camForward = glm::vec3(cos(camRotation.x) * cos(camRotation.y), sin(camRotation.x), cos(camRotation.x) * sin(camRotation.y));
        camTarget = camPos + camForward;
        view = glm::lookAt(camPos, camTarget, camUp);
        updateCamera(window, &camPos, &camRotation, &camForward);

        glClearColor(0.2f, 0.5f, 0.74f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);


        mouseDelta.x = 0;
        mouseDelta.y = 0;
        glfwPollEvents();
        glfwSwapBuffers(window);

        //model = glm::rotate(model, glm::radians(0.1f), glm::vec3(1.0f, 0.0f, 0.0));
    }

    glfwTerminate();
    return 0;
}