#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// ===== LEER SHADER =====
std::string readFile(const char* path)
{
    std::ifstream file(path);

    if (!file.is_open())
    {
        std::cout << "❌ No se pudo abrir: " << path << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// ===== CREAR SHADER =====
unsigned int createShader(const char* vertexPath, const char* fragmentPath)
{
    std::string vCode = readFile(vertexPath);
    std::string fCode = readFile(fragmentPath);

    const char* vShaderCode = vCode.c_str();
    const char* fShaderCode = fCode.c_str();

    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, NULL);
    glCompileShader(vertex);

    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

int main()
{
    if (!glfwInit())
    {
        std::cout << "Error GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Luces", NULL, NULL);
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Error GLAD\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    // ✅ CORREGIDO (nombre correcto)
    unsigned int shader = createShader("vertex.glsl.glsl", "fragment.glsl");

    // ===== CUBO =====
    float vertices[] = {
        // posiciones        // normales

        // frontal
        -0.5f,-0.5f, 0.5f,  0,0,1,
         0.5f,-0.5f, 0.5f,  0,0,1,
         0.5f, 0.5f, 0.5f,  0,0,1,
         0.5f, 0.5f, 0.5f,  0,0,1,
        -0.5f, 0.5f, 0.5f,  0,0,1,
        -0.5f,-0.5f, 0.5f,  0,0,1,

        // trasera
        -0.5f,-0.5f,-0.5f,  0,0,-1,
         0.5f,-0.5f,-0.5f,  0,0,-1,
         0.5f, 0.5f,-0.5f,  0,0,-1,
         0.5f, 0.5f,-0.5f,  0,0,-1,
        -0.5f, 0.5f,-0.5f,  0,0,-1,
        -0.5f,-0.5f,-0.5f,  0,0,-1,

        // izquierda
        -0.5f, 0.5f, 0.5f, -1,0,0,
        -0.5f, 0.5f,-0.5f, -1,0,0,
        -0.5f,-0.5f,-0.5f, -1,0,0,
        -0.5f,-0.5f,-0.5f, -1,0,0,
        -0.5f,-0.5f, 0.5f, -1,0,0,
        -0.5f, 0.5f, 0.5f, -1,0,0,

        // derecha
         0.5f, 0.5f, 0.5f,  1,0,0,
         0.5f, 0.5f,-0.5f,  1,0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,
         0.5f,-0.5f, 0.5f,  1,0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,

         // abajo
         -0.5f,-0.5f,-0.5f,  0,-1,0,
          0.5f,-0.5f,-0.5f,  0,-1,0,
          0.5f,-0.5f, 0.5f,  0,-1,0,
          0.5f,-0.5f, 0.5f,  0,-1,0,
         -0.5f,-0.5f, 0.5f,  0,-1,0,
         -0.5f,-0.5f,-0.5f,  0,-1,0,

         // arriba
         -0.5f, 0.5f,-0.5f,  0,1,0,
          0.5f, 0.5f,-0.5f,  0,1,0,
          0.5f, 0.5f, 0.5f,  0,1,0,
          0.5f, 0.5f, 0.5f,  0,1,0,
         -0.5f, 0.5f, 0.5f,  0,1,0,
         -0.5f, 0.5f,-0.5f,  0,1,0
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shader);

        // ===== MATRICES =====
        float angle = glfwGetTime();

        float model[16] = {
            std::cos(angle), 0, std::sin(angle), 0,
            0, 1, 0, 0,
           -std::sin(angle), 0, std::cos(angle), 0,
            0, 0, 0, 1
        };

        float view[16] = {
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            0,0,-3,1
        };

        float projection[16] = {
            1.299f, 0, 0, 0,
            0, 1.732f, 0, 0,
            0, 0, -1.002f, -1,
            0, 0, -0.2002f, 0
        };

        glUniformMatrix4fv(glGetUniformLocation(shader, "model"), 1, GL_FALSE, model);
        glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, view);
        glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, projection);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}