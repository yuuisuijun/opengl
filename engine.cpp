// arrumar o caminho longo dos shaders (generalizar o include/shaders/)

#include "glad/glad.h"
//#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include "shaders/shader_m.h"
#include "camera.h"

#include <iostream>
#include <stdio.h>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow *window, Shader *shader);
unsigned int loadTexture(const char *path);
unsigned int loadCubemap(std::vector<std::string> faces);
void renderScene(const Shader &shader);
void renderCube();  // later ill fix this whtvr

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = (float)SCR_WIDTH / 2.0;
float lastY = (float)SCR_HEIGHT / 2.0;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// lighting
glm::vec3 lightPos(6.0f, 0.0f, 10.0f);
glm::vec3 lightPosTV(11.7f, 1.8f, 4.5f);

// postprocessing filters
enum Filter {
    DEFAULT,
    SHARPEN,
    BLUR,
    UNSHARP,
    EDGE,
    INVERT,
    GRAY,
};

unsigned int floorVAO, wallVAO, wallWindowVAO, windowFramingVAO, ceilingVAO, doorVAO;
unsigned int carpetVAO, sofaVAO, feetRestVAO, chairVAO, dogBedVAO, 
             bookshelfVAO, bookshelfFrontVAO, paintingOneVAO, paintingTwoVAO, 
             tvStandVAO, tvVAO, tvScreenVAO;
unsigned int backwallVAO; // these should be optimized later lmao
unsigned int cubeTexture, 
            floorTexture, ceilingTexture, wallTexture, doorTexture, 
            sofaTexture, dogBedTexture, chairTexture, feetRestTexture,
            bookshelfTexture, bookshelfFrontTexture, paintingOneTexture, paintingTwoTexture,
            carpetTexture,
            tvStandTexture, tvTexture, tvScreenTexture;

int main()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LazySunday", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    // build and compile shaders
    // -------------------------
    Shader shader("include/shaders/shader.vs", "include/shaders/shader.ffs");
    Shader screenShader("include/shaders/screenshader.vs", "include/shaders/screenshader.ffs");
    Shader skyboxShader("include/shaders/skybox.vs", "include/shaders/skybox.ffs");
    Shader simpleDepthShader("include/shaders/depth.vs", "include/shaders/depth.ffs");

// set up vertex data (and buffer(s)) and configure vertex attributes
    // chao, parede frente, parede janela
    float floorVertices[] = {
        // positions          // normals    // texture Coords 
        12.0f, -0.5f,  6.0f,  0.0f, 1.0f, 0.0f, 2.0f, 0.0f,
        0.0f, -0.5f,  6.0f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 2.0f,

        12.0f, -0.5f,  6.0f,  0.0f, 1.0f, 0.0f, 2.0f, 0.0f,
        0.0f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 2.0f,
        12.0f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f, 2.0f, 2.0f
    };
    float wallVertices[] = {
        // positions          // normals    // texture Coords 
        12.0f, -0.5f,  6.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        12.0f, 3.5f,  6.0f, -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        12.0f, 3.5f, 0.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

        12.0f, -0.5f,  6.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        12.0f, -0.5f, 0.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        12.0f, 3.5f, 0.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 0.0f
    };
    float wallWindowVertices[] = {
        // positions          // texture Coords 
        // left panel
        12.0f, -0.5f,  6.0f, 0.0f, 0.0f, -1.0f,  1.0f, 1.0f,
        12.0f, 3.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        9.0f, -0.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        12.0f, 3.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        9.0f, -0.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        9.0f, 3.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        // top panel
        9.0f, 2.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        9.0f, 3.5f,  6.0f, 0.0f, 0.0f, -1.0f,  1.0f, 0.0f,
        3.0f, 2.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        9.0f, 3.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        3.0f, 2.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        3.0f, 3.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        // bottom panel
        9.0f, -0.5f,  6.0f, 0.0f, 0.0f, -1.0f,  1.0f, 1.0f,
        9.0f, 0.7f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        3.0f, -0.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        9.0f, 0.7f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        3.0f, -0.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        3.0f, 0.7f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        // right panel
        3.0f, -0.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        3.0f, 3.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        0.0f, -0.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        3.0f, 3.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        0.0f, -0.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        0.0f, 3.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        // middle panel
        6.1f, 0.7f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        6.1f, 2.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        5.9f, 0.7f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        6.1f, 2.5f,  6.0f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        5.9f, 0.7f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        5.9f, 2.5f, 6.0f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f
    };
    float windowFramingVertices[] = {
        // positions          // texture Coords 
        // left panel
        9.1f, 0.6f,  5.9f, 0.0f, 0.0f, -1.0f,  1.0f, 1.0f,
        9.1f, 2.6f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        8.9f, 0.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        9.1f, 2.6f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        8.9f, 0.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        8.9f, 2.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        8.9f, 2.4f, 5.9f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        8.9f, 2.4f, 6.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        8.9f, 0.8f, 6.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        8.9f, 0.8f, 6.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        8.9f, 0.8f, 5.9f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        8.9f, 2.4f, 5.9f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,

        9.1f, 2.6f, 5.9f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        9.1f, 0.6f, 5.9f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        9.1f, 0.6f, 6.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        9.1f, 0.6f, 6.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        9.1f, 2.6f, 6.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        9.1f, 2.6f, 5.9f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,


        // top panel
        8.9f, 2.4f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        8.9f, 2.6f,  5.9f, 0.0f, 0.0f, -1.0f,  1.0f, 0.0f,
        3.1f, 2.4f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        8.9f, 2.6f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        3.1f, 2.4f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        3.1f, 2.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        8.9f, 2.4f, 5.9f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
        8.9f, 2.4f, 6.0f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        3.1f, 2.4f, 6.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,

        3.1f, 2.4f, 6.0f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
        3.1f, 2.4f, 5.9f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        8.9f, 2.4f, 5.9f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,

        9.1f, 2.6f, 5.9f,   0.0f, 1.0f, 0.0f,  1.0f, 1.0f,
        9.1f, 2.6f, 6.0f,   0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
        2.9f, 2.6f, 6.0f,   0.0f, 1.0f, 0.0f,  0.0f, 1.0f,

        2.9f, 2.6f, 6.0f,   0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
        2.9f, 2.6f, 5.9f,   0.0f, 1.0f, 0.0f,  0.0f, 1.0f,
        9.1f, 2.6f, 5.9f,   0.0f, 1.0f, 0.0f,  0.0f, 0.0f,

        // bottom panel
        8.9f, 0.6f,  5.9f, 0.0f, 0.0f, -1.0f,  1.0f, 1.0f,
        8.9f, 0.8f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        3.1f, 0.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        8.9f, 0.8f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        3.1f, 0.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        3.1f, 0.8f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        8.9f, 0.8f, 5.9f,   0.0f, 1.0f, 0.0f,  1.0f, 1.0f,
        8.9f, 0.8f, 6.0f,   0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
        3.1f, 0.8f, 6.0f,   0.0f, 1.0f, 0.0f,  0.0f, 1.0f,

        3.1f, 0.8f, 6.0f,   0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
        3.1f, 0.8f, 5.9f,   0.0f, 1.0f, 0.0f,  0.0f, 1.0f,
        8.9f, 0.8f, 5.9f,   0.0f, 1.0f, 0.0f,  0.0f, 0.0f,

        9.1f, 0.6f, 5.9f,   0.0f, -1.0f, 0.0f,  1.0f, 1.0f,
        9.1f, 0.6f, 6.0f,   0.0f, -1.0f, 0.0f,  1.0f, 0.0f,
        2.9f, 0.6f, 6.0f,   0.0f, -1.0f, 0.0f,  0.0f, 1.0f,

        2.9f, 0.6f, 6.0f,   0.0f, -1.0f, 0.0f,  1.0f, 0.0f,
        2.9f, 0.6f, 5.9f,   0.0f, -1.0f, 0.0f,  0.0f, 1.0f,
        9.1f, 0.6f, 5.9f,   0.0f, -1.0f, 0.0f,  0.0f, 0.0f,

        // right panel
        3.1f, 0.6f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        3.1f, 2.6f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        2.9f, 0.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        3.1f, 2.6f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        2.9f, 0.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        2.9f, 2.6f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        3.1f, 2.4f, 5.9f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        3.1f, 0.8f, 5.9f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        3.1f, 0.8f, 6.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        3.1f, 0.8f, 6.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        3.1f, 2.4f, 6.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        3.1f, 2.4f, 5.9f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,

        2.9f, 2.6f, 5.9f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        2.9f, 0.6f, 5.9f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        2.9f, 0.6f, 6.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        2.9f, 0.6f, 6.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        2.9f, 2.6f, 6.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        2.9f, 2.6f, 5.9f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,

        // middle panel
        6.1f, 0.8f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        6.1f, 2.4f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        5.9f, 0.8f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,

        6.1f, 2.4f,  5.9f,  0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        5.9f, 0.8f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        5.9f, 2.4f, 5.9f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        6.1f, 2.4f, 5.9f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        6.1f, 0.8f, 5.9f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        6.1f, 0.8f, 6.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        6.1f, 0.8f, 6.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        6.1f, 2.4f, 6.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        6.1f, 2.4f, 5.9f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,

        5.9f, 2.4f, 5.9f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        5.9f, 0.8f, 5.9f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        5.9f, 0.8f, 6.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        5.9f, 0.8f, 6.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        5.9f, 2.4f, 6.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        5.9f, 2.4f, 5.9f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f
    };
    // these should be reworked later
    float backwallVertices[] = {
        // positions          // normals    // texture Coords 
        0.0f, -0.5f,  6.0f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 3.5f,  6.0f, 1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        0.0f, 3.5f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

        0.0f, -0.5f,  6.0f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        0.0f, 3.5f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0f
    };
    float ceilingVertices[] = {
        // positions          // normals    // texture Coords 
        12.0f, 3.5f,  6.0f,  0.0f, -1.0f, 0.0f, 2.0f, 0.0f,
        0.0f, 3.5f,  6.0f,  0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 3.5f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, 2.0f,

        12.0f, 3.5f,  6.0f,  0.0f, -1.0f, 0.0f, 2.0f, 0.0f,
        0.0f, 3.5f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, 2.0f,
        12.0f, 3.5f, 0.0f,  0.0f, -1.0f, 0.0f, 2.0f, 2.0f
    };

    // furniture
    float carpetVertices[] = {
        // positions          //normals // texture Coords 
        8.0f, -0.5f,  5.8f,  0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
        1.0f, -0.5f,  5.8f,  0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
        1.0f, -0.5f, 1.0f,   0.0f, 1.0f, 0.0f,  0.0f, 1.0f,

        8.0f, -0.5f,  5.8f,  0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
        1.0f, -0.5f, 1.0f,  0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
        8.0f, -0.5f, 1.0f,  0.0f, 1.0f, 0.0f,   1.0f, 1.0f
    };
    float sofaVertices[] = {
        // positions          // normals    // texture Coords 
        // feet area a-b-c
        -3.0f, 0.0f, 0.0f,  0.0f, 0.6f, -0.4f,   1.0f, 0.0f,
        -2.5f, 1.0f, 1.5f,  0.0f, 0.6f, -0.4f,   0.0f, 0.0f,
        3.0f, 0.0f, 0.0f,  0.0f, 0.6f, -0.4f,   0.0f, 1.0f,
            // b-d-c
        -2.5f, 1.0f, 1.5f,  0.0f, 0.6f, -0.4f,   1.0f, 0.0f,
        2.5f, 1.0f, 1.5f,  0.0f, 0.6f, -0.4f,   0.0f, 1.0f,
        3.0f, 0.0f, 0.0f,  0.0f, 0.6f, -0.4f,   1.0f, 1.0f,

        // back area b-e-d
        -2.5f, 1.0f, 1.5f,  0.0f, 0.4f, -0.6f,   1.0f, 0.0f,
        -3.0f, 2.0f, 2.0f,  0.0f, 0.4f, -0.6f,   0.0f, 1.0f,
        2.5f, 1.0f, 1.5f,  0.0f, 0.4f, -0.6f,    1.0f, 1.0f,
            // e-f-d
        -3.0f, 2.0f, 2.0f,  0.0f, 0.4f, -0.6f, 1.0f, 0.0f,
        3.0f, 2.0f, 2.0f,  0.0f, 0.4f, -0.6f, 0.0f, 0.0f,
        2.5f, 1.0f, 1.5f,  0.0f, 0.4f, -0.6f, 0.0f, 1.0f,

        // armrest left  g-e-b
        -3.0f, 2.0f, 0.0f,  0.3f, 0.2f, -0.5f, 1.0f, 0.0f,
        -3.0f, 2.0f, 2.0f,  0.3f, 0.2f, -0.5f, 0.0f, 0.0f,
        -2.5f, 1.0f, 1.5f,  0.3f, 0.2f, -0.5f, 0.0f, 1.0f,
        // sidefeet left g-b-a
        -3.0f, 2.0f, 0.0f,  0.3f, 0.5f, -0.2f, 1.0f, 0.0f,
        -2.5f, 1.0f, 1.5f,  0.3f, 0.5f, -0.2f, 0.0f, 0.0f,
        -3.0f, 0.0f, 0.0f,  0.3f, 0.5f, -0.2f, 0.0f, 1.0f,

        // armrest right h-f-d
        3.0f, 2.0f, 0.0f,   -0.3f, 0.2f, -0.5f, 1.0f, 0.0f,
        3.0f, 2.0f, 2.0f,   -0.3f, 0.2f, -0.5f, 0.0f, 0.0f,
        2.5f, 1.0f, 1.5f,   -0.3f, 0.2f, -0.5f, 0.0f, 1.0f,
        // sidefeet right h-d-c
        3.0f, 2.0f, 0.0f,   -0.3f, 0.5f, -0.2f, 1.0f, 0.0f,
        2.5f, 1.0f, 1.5f,   -0.3f, 0.5f, -0.2f, 0.0f, 0.0f,
        3.0f, 0.0f, 0.0f,   -0.3f, 0.5f, -0.2f, 0.0f, 1.0f,

        // side left a-g-i
        -3.0f, 0.0f, 0.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        -3.0f, 2.0f, 0.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -3.0f, 0.0f, 2.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            // g-e-i
        -3.0f, 2.0f, 0.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        -3.0f, 2.0f, 2.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        -3.0f, 0.0f, 2.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,

        // side right c-h-j
        3.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        3.0f, 2.0f, 0.0f,  1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        3.0f, 0.0f, 2.0f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            // h-f-j
        3.0f, 2.0f, 0.0f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        3.0f, 2.0f, 2.0f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        3.0f, 0.0f, 2.0f,  1.0f, 0.0f, 0.0f, 1.0f, 1.0f,

        // back e-i-j
        -3.0f, 2.0f, 2.0f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        -3.0f, 0.0f, 2.0f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        3.0f, 0.0f, 2.0f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
            // e-f-j
        -3.0f, 2.0f, 2.0f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        3.0f, 2.0f, 2.0f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        3.0f, 0.0f, 2.0f,  0.0f, 0.0f, 1.0f, 1.0f, 1.0f,

        // floor a-i-c
        -3.0f, 0.0f, 0.0f,  0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        -3.0f, 0.0f, 2.0f,  0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        3.0f, 0.0f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
            // i-j-c
        -3.0f, 0.0f, 2.0f,  0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        3.0f, 0.0f, 2.0f,  0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        3.0f, 0.0f, 0.0f,  0.0f, -1.0f, 0.0f, 1.0f, 1.0f
    };
    float feetRestVertices[] = {
        // normals are kinda fucked up but we dont mind them :)
        // positions          // normals    // texture Coords 
            // a-b-c
        -0.8f, 0.0f, 0.2f, -3.0f, -2.0f, 3.0f, 1.0f, 0.0f,
        0.3f, 0.0f, 1.0f,  -3.0f, -2.0f, 3.0f, 0.0f, 0.0f,
        0.6f, 0.0f, -0.2f,  -3.0f, -2.0f, 3.0f, 0.0f, 1.0f,
            //a-b-d
        -0.8f, 0.0f, 0.2f, 0.0f, -2.23f, -4.46f, 1.0f, 0.0f,
        0.3f, 0.0f, 1.0f,   0.0f, -2.23f, -4.46f, 0.0f, 0.0f, 
        0.0f, -1.0f, 0.5f, 0.0f, -2.23f, -4.46f, 0.0f, 1.0f, 
            //b-d-c
        0.3f, 0.0f, 1.0f,  1.5f, -2.0f, 1.5f, 1.0f, 0.0f, 
        0.0f, -1.0f, 0.5f,  1.5f, -2.0f, 1.5f, 0.0f, 0.0f,
        0.6f, 0.0f, -0.2f,   1.5f, -2.0f, 1.5f, 0.0f, 1.0f, 
            //a-c-d
        -0.8f, 0.0f, 0.2f,  0.0f, 4.0f, 0.0f, 1.0f, 0.0f, 
        0.6f, 0.0f, -0.2f,  0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 
        0.0f, -1.0f, 0.5f, 0.0f, 4.0f, 0.0f, 0.0f, 1.0f
    };
    float chairVertices[] = {
        // normals are kinda fucked up but we dont mind them :)
        // positions          // normals    // texture Coords 
            // a-b-c
        -0.8f, 0.0f, 0.2f, -3.0f, -2.0f, 3.0f, 1.0f, 0.0f,
        0.3f, 0.0f, 1.0f,  -3.0f, -2.0f, 3.0f, 0.0f, 0.0f,
        0.6f, 0.0f, -0.2f,  -3.0f, -2.0f, 3.0f, 0.0f, 1.0f,
            //a-b-d
        -0.8f, 0.0f, 0.2f, 0.0f, -2.23f, -4.46f, 1.0f, 0.0f,
        0.3f, 0.0f, 1.0f,   0.0f, -2.23f, -4.46f, 0.0f, 0.0f, 
        0.0f, 1.0f, 0.5f, 0.0f, -2.23f, -4.46f, 0.0f, 1.0f, 
            //b-d-c
        0.3f, 0.0f, 1.0f,  1.5f, -2.0f, 1.5f, 1.0f, 0.0f, 
        0.0f, 1.0f, 0.5f,  1.5f, -2.0f, 1.5f, 0.0f, 0.0f,
        0.6f, 0.0f, -0.2f,   1.5f, -2.0f, 1.5f, 0.0f, 1.0f, 
            //a-c-d
        -0.8f, 0.0f, 0.2f,  0.0f, 4.0f, 0.0f, 1.0f, 0.0f, 
        0.6f, 0.0f, -0.2f,  0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 
        0.0f, 1.0f, 0.5f, 0.0f, 4.0f, 0.0f, 0.0f, 1.0f,
            // e-f-g
        0.8f, 1.0f, 0.6f,   0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        -0.6f, 1.0f, 1.2f,   0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.3f, 1.0f, -0.5f,   0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
            // f-h-g
        -0.6f, 1.0f, 1.2f,   0.7f, 0.0f, 0.5f, 1.0f, 0.0f,
        -1.2f, 2.0f, 0.4f,   0.7f, 0.0f, 0.5f, 0.0f, 0.0f,
        -0.3f, 1.0f, -0.5f,   0.7f, 0.0f, 0.5f, 0.0f, 1.0f
    };
    float dogBedVertices[] = {
        // floor a-b-c
        0.0f, 0.4f, 0.0f,   0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 0.4f, 1.0f,   0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.4f, 1.0f,   0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
            // a-d-b
        0.0f, 0.4f, 0.0f,   0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 0.4f, 0.0f,   0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        1.0f, 0.4f, 1.0f,   0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
        // front a-g-c
        0.0f, 0.4f, 0.0f,   -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 1.0f, 1.0f,   -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.4f, 1.0f,   -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            // a-e-g
        0.0f, 0.4f, 0.0f,   -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 1.0f, 0.0f,   -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 1.0f,   -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        // sideright c-i-b
        0.0f, 0.4f, 1.0f,   0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 1.0f,   0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        1.0f, 0.4f, 1.0f,   0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
            // c-g-i
        0.0f, 0.4f, 1.0f,   0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        0.0f, 1.0f, 1.0f,   0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 1.0f,   0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        // sideleft a-h-e
        0.0f, 0.4f, 0.0f,   0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,   0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,   0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
            // a-d-h
        0.0f, 0.4f, 0.0f,   0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        1.0f, 0.4f, 0.0f,   0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 0.0f,   0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        // back i-h-d
        1.0f, 1.0f, 1.0f,   1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,   1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 0.4f, 0.0f,   1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
            // i-d-b
        1.0f, 1.0f, 1.0f,   1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 0.4f, 0.0f,   1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        1.0f, 0.4f, 1.0f,   1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        // top  e-f-g
        0.0f, 1.0f, 0.0f,   0.8f, 0.6f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.7f, 0.5f,   0.8f, 0.6f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 1.0f,   0.8f, 0.6f, 0.0f, 0.0f, 1.0f,
            // e-h-f
        0.0f, 1.0f, 0.0f,   0.0f, 0.6f, 0.8f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,   0.0f, 0.6f, 0.8f, 0.0f, 0.0f,
        0.5f, 0.7f, 0.5f,   0.0f, 0.6f, 0.8f, 0.0f, 1.0f,
            // i-f-h
        1.0f, 1.0f, 1.0f,   -0.8f, 0.6f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.7f, 0.5f,   -0.8f, 0.6f, 0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 0.0f,   -0.8f, 0.6f, 0.0f, 0.0f, 1.0f,
            // i-g-f
        1.0f, 1.0f, 1.0f,   0.0f, 0.6f, -0.8f, 1.0f, 0.0f,
        0.0f, 1.0f, 1.0f,   0.0f, 0.6f, -0.8f, 0.0f, 0.0f,
        0.5f, 0.7f, 0.5f,   0.0f, 0.6f, -0.8f, 0.0f, 1.0f
    };
    float bookshelfVertices[] = {
        11.5f, 3.0f, 0.0f,  0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        12.0f, 3.0f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        12.0f, 3.0f, 3.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f,

        12.0f, 3.0f, 3.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        11.5f, 3.0f, 3.0f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        11.5f, 3.0f, 0.0f,  0.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        11.5f, 3.0f, 3.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        12.0f, 3.0f, 3.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        12.0f, -0.5f, 3.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,

        12.0f, -0.5f, 3.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        11.5f, -0.5f, 3.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        11.5f, 3.0f, 3.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f
    };
    float bookshelfFrontVertices[] = {
        11.5f, 3.0f, 0.0f, -1.0f, 0.0f, 0.0f, 2.0f, 0.0f,
        11.5f, 3.0f, 3.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        11.5f, -0.5f, 3.0f, -1.0f, 0.0f, 0.0f, 0.0f, 2.0f,

        11.5f, -0.5f, 3.0f, -1.0f, 0.0f, 0.0f, 0.0f, 2.0f,
        11.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 2.0f, 2.0f,
        11.5f, 3.0f, 0.0f, -1.0f, 0.0f, 0.0f, 2.0f, 0.0f
    };
    float tvStandVertices[] = {
        11.5f, 0.8f, 3.0f,  0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        12.0f, 0.8f, 3.0f,  0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        12.0f, 0.8f, 6.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f,

        12.0f, 0.8f, 6.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        11.5f, 0.8f, 6.0f,  0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        11.5f, 0.8f, 3.0f,  0.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        11.5f, 0.8f, 3.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        11.5f, 0.8f, 6.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        11.5f, -0.5f, 6.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        11.5f, -0.5f, 6.0f,  -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        11.5f, -0.5f, 3.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        11.5f, 0.8f, 3.0f,  -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,

        11.5f, 0.8f, 6.0f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        12.0f, 0.8f, 6.0f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        12.0f, -0.5f, 6.0f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,

        12.0f, -0.5f, 6.0f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        11.5f, -0.5f, 6.0f,  0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        11.5f, 0.8f, 6.0f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f
    };
    float tvVertices[] = {
        11.8f, 2.0f, 3.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        11.8f, 2.0f, 5.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        11.8f, 0.8f, 5.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        11.8f, 0.8f, 5.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        11.8f, 0.8f, 3.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        11.8f, 2.0f, 3.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
    };
    float tvScreenVertices[] = {
        11.75f, 1.8f, 3.7f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        11.75f, 1.8f, 5.3f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        11.75f, 1.0f, 5.3f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,

        11.75f, 1.0f, 5.3f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        11.75f, 1.0f, 3.7f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        11.75f, 1.8f, 3.7f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f
    };
    float paintingOneVertices[] = {
        7.5f, 3.0f, 0.01f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        11.0f, 3.0f, 0.01f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        11.0f, 0.5f, 0.01f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,

        11.0f, 0.5f, 0.01f,   0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        7.5f, 0.5f, 0.01f,  0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        7.5f, 3.0f, 0.01f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f
    };
    float paintingTwoVertices[] = {
        2.0f, 2.5f, 0.01f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        6.0f, 2.5f, 0.01f,  0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        6.0f, 1.0f, 0.01f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,

        6.0f, 1.0f, 0.01f,  0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        2.0f, 1.0f, 0.01f,  0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        2.0f, 2.5f, 0.01f,  0.0f, 0.0f, 1.0f, 1.0f, 0.0f
    };
    float doorVertices[] = {
        0.01f, 3.0f, 0.4f,  1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.01f, 3.0f, 3.0f,  1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.01f, -0.5f, 3.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,

        0.01f, -0.5f, 3.0f,  1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.01f, -0.5f, 0.4f,  1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        0.01f, 3.0f, 0.4f,   1.0f, 0.0f, 0.0f, 1.0f, 0.0f
    };

    // pro screenshader
    float quadVertices[] = { // vertex attributes for a quad that fills the entire screen in Normalized Device Coordinates.
        // positions   // texCoords
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,

        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };
    float skyboxVertices[] = {
        // positions          
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };
//

// vao and vbo bs section
    // make helper functions
    // plane VAO
    unsigned int floorVBO;
    glGenVertexArrays(1, &floorVAO);
    glGenBuffers(1, &floorVBO);
    glBindVertexArray(floorVAO);
    glBindBuffer(GL_ARRAY_BUFFER, floorVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(floorVertices), &floorVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    unsigned int wallVBO;
    glGenVertexArrays(1, &wallVAO);
    glGenBuffers(1, &wallVBO);
    glBindVertexArray(wallVAO);
    glBindBuffer(GL_ARRAY_BUFFER, wallVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(wallVertices), &wallVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    unsigned int wallWindowVBO;
    glGenVertexArrays(1, &wallWindowVAO);
    glGenBuffers(1, &wallWindowVBO);
    glBindVertexArray(wallWindowVAO);
    glBindBuffer(GL_ARRAY_BUFFER, wallWindowVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(wallWindowVertices), &wallWindowVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    unsigned int windowFramingVBO;
    glGenVertexArrays(1, &windowFramingVAO);
    glGenBuffers(1, &windowFramingVBO);
    glBindVertexArray(windowFramingVAO);
    glBindBuffer(GL_ARRAY_BUFFER, windowFramingVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(windowFramingVertices), &windowFramingVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // carpet VAO
    unsigned int carpetVBO;
    glGenVertexArrays(1, &carpetVAO);
    glGenBuffers(1, &carpetVBO);
    glBindVertexArray(carpetVAO);
    glBindBuffer(GL_ARRAY_BUFFER, carpetVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(carpetVertices), &carpetVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));

    // sofa VBO
    unsigned int sofaVBO;
    glGenVertexArrays(1, &sofaVAO);
    glGenBuffers(1, &sofaVBO);
    glBindVertexArray(sofaVAO);
    glBindBuffer(GL_ARRAY_BUFFER, sofaVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(sofaVertices), &sofaVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // feetRest VBO
    unsigned int feetRestVBO;
    glGenVertexArrays(1, &feetRestVAO);
    glGenBuffers(1, &feetRestVBO);
    glBindVertexArray(feetRestVAO);
    glBindBuffer(GL_ARRAY_BUFFER, feetRestVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(feetRestVertices), &feetRestVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // feetRest VBO
    unsigned int chairVBO;
    glGenVertexArrays(1, &chairVAO);
    glGenBuffers(1, &chairVBO);
    glBindVertexArray(chairVAO);
    glBindBuffer(GL_ARRAY_BUFFER, chairVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(chairVertices), &chairVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // dogBed VBO
    unsigned int dogBedVBO;
    glGenVertexArrays(1, &dogBedVAO);
    glGenBuffers(1, &dogBedVBO);
    glBindVertexArray(dogBedVAO);
    glBindBuffer(GL_ARRAY_BUFFER, dogBedVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(dogBedVertices), &dogBedVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // bookshelf VBO
    unsigned int bookshelfVBO;
    glGenVertexArrays(1, &bookshelfVAO);
    glGenBuffers(1, &bookshelfVBO);
    glBindVertexArray(bookshelfVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bookshelfVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bookshelfVertices), &bookshelfVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // bookshelfBooks VBO
    unsigned int bookshelfFrontVBO;
    glGenVertexArrays(1, &bookshelfFrontVAO);
    glGenBuffers(1, &bookshelfFrontVBO);
    glBindVertexArray(bookshelfFrontVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bookshelfFrontVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bookshelfFrontVertices), &bookshelfFrontVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // tvStand VBO
    unsigned int tvStandVBO;
    glGenVertexArrays(1, &tvStandVAO);
    glGenBuffers(1, &tvStandVBO);
    glBindVertexArray(tvStandVAO);
    glBindBuffer(GL_ARRAY_BUFFER, tvStandVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(tvStandVertices), &tvStandVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // tv VBO
    unsigned int tvVBO;
    glGenVertexArrays(1, &tvVAO);
    glGenBuffers(1, &tvVBO);
    glBindVertexArray(tvVAO);
    glBindBuffer(GL_ARRAY_BUFFER, tvVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(tvVertices), &tvVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // tvScreen VBO
    unsigned int tvScreenVBO;
    glGenVertexArrays(1, &tvScreenVAO);
    glGenBuffers(1, &tvScreenVBO);
    glBindVertexArray(tvScreenVAO);
    glBindBuffer(GL_ARRAY_BUFFER, tvScreenVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(tvScreenVertices), &tvScreenVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // paintingOne VBO
    unsigned int paintingOneVBO;
    glGenVertexArrays(1, &paintingOneVAO);
    glGenBuffers(1, &paintingOneVBO);
    glBindVertexArray(paintingOneVAO);
    glBindBuffer(GL_ARRAY_BUFFER, paintingOneVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(paintingOneVertices), &paintingOneVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // paintingTwo VBO
    unsigned int paintingTwoVBO;
    glGenVertexArrays(1, &paintingTwoVAO);
    glGenBuffers(1, &paintingTwoVBO);
    glBindVertexArray(paintingTwoVAO);
    glBindBuffer(GL_ARRAY_BUFFER, paintingTwoVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(paintingTwoVertices), &paintingTwoVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // door VBO
    unsigned int doorVBO;
    glGenVertexArrays(1, &doorVAO);
    glGenBuffers(1, &doorVBO);
    glBindVertexArray(doorVAO);
    glBindBuffer(GL_ARRAY_BUFFER, doorVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(doorVertices), &doorVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));


    // remove later
    unsigned int ceilingVBO;
    glGenVertexArrays(1, &ceilingVAO);
    glGenBuffers(1, &ceilingVBO);
    glBindVertexArray(ceilingVAO);
    glBindBuffer(GL_ARRAY_BUFFER, ceilingVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(ceilingVertices), &ceilingVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    unsigned int backwallVBO;
    glGenVertexArrays(1, &backwallVAO);
    glGenBuffers(1, &backwallVBO);
    glBindVertexArray(backwallVAO);
    glBindBuffer(GL_ARRAY_BUFFER, backwallVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(backwallVertices), &backwallVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    
    // screen quad VAO
    unsigned int quadVAO, quadVBO;
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    // skybox VAO
    unsigned int skyboxVAO, skyboxVBO;
    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);


// load textures
    cubeTexture = loadTexture("resources/textures/moc.png");
    floorTexture = loadTexture("resources/textures/wood-floor.jpg");
    ceilingTexture = loadTexture("resources/textures/plaster-ceiling.jpg");
    wallTexture = loadTexture("resources/textures/plaster-wall.jpg");
    sofaTexture = loadTexture("resources/textures/fabric-sofa.jpg");
    dogBedTexture = loadTexture("resources/textures/fabric-dogbed.jpg");
    chairTexture = loadTexture("resources/textures/leather-chair.jpg");
    feetRestTexture = loadTexture("resources/textures/leather-feetrest.jpg");
    carpetTexture = loadTexture("resources/textures/cowrug.png");

    doorTexture = loadTexture("resources/textures/door.png");
    bookshelfTexture = loadTexture("resources/textures/wood-bookshelf.jpg");
    bookshelfFrontTexture = loadTexture("resources/textures/bookshelf.jpg");
    tvStandTexture = loadTexture("resources/textures/wood-tvstand.jpg");
    tvTexture = loadTexture("resources/textures/asphalt-tv.jpg");
    tvScreenTexture = loadTexture("resources/textures/miku.gif");
    paintingOneTexture = loadTexture("resources/textures/painting-burning-skull.png");
    paintingTwoTexture = loadTexture("resources/textures/painting-finding.png");

    std::vector<std::string> faces_day
    {
        "resources/textures/skybox-day/px.jpg",
        "resources/textures/skybox-day/nx.jpg",
        "resources/textures/skybox-day/py.jpg",
        "resources/textures/skybox-day/ny.jpg",
        "resources/textures/skybox-day/pz.jpg",
        "resources/textures/skybox-day/nz.jpg",
    }; 
    std::vector<std::string> faces_night
    {
        "resources/textures/skybox-night/px.jpg",
        "resources/textures/skybox-night/nx.jpg",
        "resources/textures/skybox-night/py.jpg",
        "resources/textures/skybox-night/ny.jpg",
        "resources/textures/skybox-night/pz.jpg",
        "resources/textures/skybox-night/nz.jpg",
    };
    unsigned int cubemapTextureDay = loadCubemap(faces_day);
    unsigned int cubemapTextureNight = loadCubemap(faces_night);

// depthMap
    // SUN
    // depth map FBO
    const unsigned int SHADOW_WIDTH = 2048, SHADOW_HEIGHT = 2048;
    unsigned int depthMapFBO;
    glGenFramebuffers(1, &depthMapFBO);
    // depth texture
    unsigned int depthMap;
    glGenTextures(1, &depthMap);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0, 1.0, 1.0, 1.0 };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    // attach depth texture as FBO's depth buffer
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // TV
    // depth map FBO
    unsigned int depthMapTVFBO;
    glGenFramebuffers(1, &depthMapTVFBO);
    // depth texture
    unsigned int depthMapTV;
    glGenTextures(1, &depthMapTV);
    glBindTexture(GL_TEXTURE_2D, depthMapTV);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
    // attach depth texture as FBO's depth buffer
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapTVFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMapTV, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
//

// shader configuration
    shader.use();
    shader.setInt("diffuseTexture", 0);
    shader.setInt("shadowMap", 1);
    shader.setInt("shadowMapTV", 2);

    screenShader.use();
    screenShader.setInt("screenTexture", 0);

    skyboxShader.use();
    skyboxShader.setInt("skyboxDay", 0);
    skyboxShader.setInt("skyboxNight", 1);
//

// framebuffer configuration
    unsigned int framebuffer;
    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
    // create a color attachment texture
    unsigned int textureColorbuffer;
    glGenTextures(1, &textureColorbuffer);
    glBindTexture(GL_TEXTURE_2D, textureColorbuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, SCR_WIDTH, SCR_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureColorbuffer, 0);
    // create a renderbuffer object for depth and stencil attachment (we won't be sampling these)
    unsigned int rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, SCR_WIDTH, SCR_HEIGHT); // use a single renderbuffer object for both a depth AND stencil buffer.
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo); // now actually attach it
    // now that we actually created the framebuffer and added all attachments we want to check if it is actually complete now
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // draw as wireframe
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
//

// render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // per-frame time logic
        // --------------------
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        // -----
        processInput(window, &screenShader);

        // shadows, then screenquad, then final
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glCullFace(GL_FRONT);

        // Sun position
        float yValue = sin(glfwGetTime()/2.0f) * 3.0f;
        lightPos.x = 6.0f + cos(glfwGetTime()/2.0f) * 9.0f;
        lightPos.y = yValue;  
        lightPos.z = 10.0f;
        // Light gradient and color
        float dim = yValue * 0.2f;
        glm::vec3 lightColor;
        if (yValue < -1.0f)     // below this is night
            lightColor = glm::vec3(0.0f);
        else if (yValue > 1.0f) {    // above this is the day gradient
            lightColor = glm::vec3(0.8f + dim, 0.7f + dim, 0.5f + dim);
        }
        else {              // otherwise ([-1.0, 1.0]) is sunset/sunrise gradient
            dim = dim*2.5f;
            lightColor = glm::vec3(0.5f + dim, 0.4f + dim, 0.2f + dim);
        }
    

        glm::mat4 lightProjection, lightView;
        glm::mat4 lightSpaceMatrix;
        float near_plane = 1.0f, far_plane = 20.5f;
        // lightProjection = glm::perspective(glm::radians(45.0f), (GLfloat)SHADOW_WIDTH / (GLfloat)SHADOW_HEIGHT, near_plane, far_plane); 
        // note that if you use a perspective projection matrix 
        // you'll have to change the light position as the current light position 
        // isn't enough to reflect the whole scene
        lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
        lightView = glm::lookAt(lightPos, glm::vec3(6.0f, 0.0f, 3.0f), glm::vec3(0.0, 0.0, 1.0));
        lightSpaceMatrix = lightProjection * lightView;
        // render from light pov
        if (yValue >= -0.9f) {
            simpleDepthShader.use();
            simpleDepthShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
            glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
            glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
            glClear(GL_DEPTH_BUFFER_BIT);
            renderScene(simpleDepthShader);
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            // reset viewport
            glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            glCullFace(GL_BACK);
        }
        else {
            lightPos = glm::vec3(-5.0f, 0.0f, 0.0f);
            lightView = glm::lookAt(lightPos, glm::vec3(-6.0f, 0.0f, 0.0f), glm::vec3(0.0, 0.0, 1.0));
            lightSpaceMatrix = lightProjection * lightView;
        }

        // tv shadow render
        glm::vec3 lightColorTV;
        if (yValue < -1.3f ) {
            float flicker = sin(glfwGetTime()*6);
            flicker = glm::clamp(flicker, 0.0f, 0.1f);
            
            lightColorTV = glm::vec3(0.3f+0.5*flicker, 0.3f+0.5*flicker, 1.0f+flicker);
        }
        else {
            lightColorTV = glm::vec3(0.0f);
        }    

        glm::mat4 lightProjectionTV, lightViewTV;
        glm::mat4 lightSpaceMatrixTV;
        near_plane = 0.5f, far_plane = 15.5f;
        lightProjectionTV = glm::ortho(-10.0f, 10.0f, -5.0f, 5.0f, near_plane, far_plane);
        lightViewTV = glm::lookAt(lightPosTV, glm::vec3(4.0f, 1.7f, 5.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        lightSpaceMatrixTV = lightProjectionTV * lightViewTV;
        // render from light pov
        simpleDepthShader.use();
        simpleDepthShader.setMat4("lightSpaceMatrix", lightSpaceMatrixTV);
        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, depthMapTVFBO);
        glClear(GL_DEPTH_BUFFER_BIT);
        renderScene(simpleDepthShader);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        // reset viewport
        glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glCullFace(GL_BACK);


        // bind to framebuffer and draw scene as we normally would to color texture 
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
        glEnable(GL_DEPTH_TEST); // enable depth testing (is disabled for rendering screen-space quad)

        // make sure we clear the framebuffer's content
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // render normally
        // ------
        shader.use();
        //glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        shader.setVec3("viewPos", camera.Position);
        shader.setVec3("lightPos", lightPos);
        shader.setVec3("lightColor", lightColor);
        shader.setMat4("lightSpaceMatrix", lightSpaceMatrix);

        shader.setVec3("lightPosTV", lightPosTV);
        shader.setVec3("lightColorTV", lightColorTV);
        shader.setMat4("lightSpaceMatrixTV", lightSpaceMatrixTV);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, depthMapTV);
        renderScene(shader);
        

        // draw skybox as last
        glDepthFunc(GL_LEQUAL);  
        skyboxShader.use();
        view = glm::mat4(glm::mat3(camera.GetViewMatrix())); 
        skyboxShader.setMat4("view", view);
        skyboxShader.setMat4("projection", projection);
        skyboxShader.setFloat("yValue", yValue);
        // skybox cube
        glBindVertexArray(skyboxVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTextureDay);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTextureNight);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS); // set depth function back to default


        // now bind back to default framebuffer and draw a quad plane with the attached framebuffer color texture
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_DEPTH_TEST); // disable depth test so screen-space quad isn't discarded due to depth test.
        // clear all relevant buffers
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // set clear color to white (not really necessary actually, since we won't be able to see behind the quad anyways)
        glClear(GL_COLOR_BUFFER_BIT);

        screenShader.use();
        glBindVertexArray(quadVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureColorbuffer);	// use the color attachment texture as the texture of the quad plane
        glDrawArrays(GL_TRIANGLES, 0, 6);


        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
        // add the others lmao
    glDeleteVertexArrays(1, &floorVAO);
    glDeleteVertexArrays(1, &wallVAO);
    glDeleteVertexArrays(1, &wallWindowVAO);
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &floorVBO);
    glDeleteBuffers(1, &wallVBO);
    glDeleteBuffers(1, &wallWindowVBO);
    glDeleteBuffers(1, &quadVBO);
    glDeleteRenderbuffers(1, &rbo);
    glDeleteFramebuffers(1, &framebuffer);

    glfwTerminate();
    return 0;
}

// scene loop
void renderScene(const Shader &shader) {
    // floor
    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    glBindVertexArray(floorVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, floorTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // wall
    glBindVertexArray(wallVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // wallWindow
    glBindVertexArray(wallWindowVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glDrawArrays(GL_TRIANGLES, 0, 30);
    // windowFraming
    glBindVertexArray(windowFramingVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, floorTexture);
    glDrawArrays(GL_TRIANGLES, 0, 90);
    // ceiling
    model = glm::scale(model, glm::vec3(1.1f, 1.0f, 1.1f));
    model = glm::translate(model, glm::vec3(-0.5f, 0.0f, -0.25f));
    shader.setMat4("model", model);
    glBindVertexArray(ceilingVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ceilingTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // backwall
    model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    glBindVertexArray(backwallVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // oppositewall from window
    model = glm::mat4(1.0f);
    model = glm::scale(model, glm::vec3(2.0f, 1.0f, 1.0f));
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::translate(model, glm::vec3(-12.0f, 0.0f, 0.0f));
    shader.setMat4("model", model);
    glBindVertexArray(wallVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, wallTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // carpet
    model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(-40.0f), glm::normalize(glm::vec3(0.0, -1.0, 0.0)));
    model = glm::translate(model, glm::vec3(-2.5f, 0.0f, 2.6f));
    model = glm::scale(model, glm::vec3(0.8f));
    shader.setMat4("model", model);
    glBindVertexArray(carpetVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, carpetTexture);
    model = glm::translate(model, glm::vec3(0.0f, 0.01f, 0.0f));
    shader.setMat4("model", model);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    // feetrest
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(3.0f, 0.45f, 3.8f));
    model = glm::rotate(model, glm::radians(25.0f), glm::normalize(glm::vec3(0.0, -1.0, 0.0)));
    model = glm::scale(model, glm::vec3(0.9f, 1.3f, 0.9f));
    shader.setMat4("model", model);
    glBindVertexArray(feetRestVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, feetRestTexture);
    glDrawArrays(GL_TRIANGLES, 0, 12);
    // chair
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(1.5f, -0.495f, 4.3f));
    model = glm::rotate(model, glm::radians(-35.0f), glm::normalize(glm::vec3(0.0, -1.0, 0.0)));
    model = glm::scale(model, glm::vec3(0.9f));
    shader.setMat4("model", model);
    glBindVertexArray(chairVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, chairTexture);
    glDrawArrays(GL_TRIANGLES, 0, 18);
    // dogbed
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(5.5f, -0.795f, 3.0f));
    model = glm::scale(model, glm::vec3(1.2f, 0.6, 1.2f));
    shader.setMat4("model", model);
    glBindVertexArray(dogBedVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, dogBedTexture);
    glDrawArrays(GL_TRIANGLES, 0, 42);
    // sofa
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(10.0f, -0.495f, 4.0f));
    model = glm::rotate(model, glm::radians(90.0f), glm::normalize(glm::vec3(0.0, -1.0, 0.0)));
    model = glm::scale(model, glm::vec3(0.6f, 0.8f, 0.8f));
    shader.setMat4("model", model);
    glBindVertexArray(sofaVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, sofaTexture);
    glDrawArrays(GL_TRIANGLES, 0, 48);

    // bookshelf
    model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    glBindVertexArray(bookshelfVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, bookshelfTexture);
    glDrawArrays(GL_TRIANGLES, 0, 12);
    // bookshelfFront
    glBindVertexArray(bookshelfFrontVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, bookshelfFrontTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // tvStand
    glBindVertexArray(tvStandVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tvStandTexture);
    glDrawArrays(GL_TRIANGLES, 0, 18);
    // tv
    glBindVertexArray(tvVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tvTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // tvScreen
    glBindVertexArray(tvScreenVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tvScreenTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // paintingOne
    glBindVertexArray(paintingOneVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, paintingOneTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // paintingTwo
    glBindVertexArray(paintingTwoVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, paintingTwoTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    // door
    glBindVertexArray(doorVAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, doorTexture);
    glDrawArrays(GL_TRIANGLES, 0, 6);


    // ground
    // model = glm::mat4(1.0f);
    // model = glm::translate(model, glm::vec3(-30.0f, -0.55f, -20.0f));
    // model = glm::scale(model, glm::vec3(100.0f));
    // shader.setMat4("model", model);
    // glBindVertexArray(groundVAO);
    // glActiveTexture(GL_TEXTURE0);
    // glBindTexture(GL_TEXTURE_2D, carpetTexture);
    // glDrawArrays(GL_TRIANGLES, 0, 48);

    /*  fuck dem cubes
    model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(4.0f, 1.5f, 4.0f));
    model = glm::scale(model, glm::vec3(0.5f));
    shader.setMat4("model", model);
    renderCube();

    
    model = glm::mat4(1.0f);
    model = glm::translate(model, lightPosTV);
    model = glm::scale(model, glm::vec3(0.15f));
    shader.setMat4("model", model);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, cubeTexture);
    renderCube();
    */
    
    model = glm::mat4(1.0f);
    model = glm::translate(model, lightPos);
    model = glm::translate(model, glm::vec3(0.0f, 2.0f, 0.0f));
    model = glm::rotate(model, glm::radians(60.0f), glm::normalize(glm::vec3(1.0, 0.0, 1.0)));
    model = glm::scale(model, glm::vec3(0.15));
    shader.setMat4("model", model);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, cubeTexture);
    renderCube();

}


// renderCube() renders a 1x1 3D cube in NDC.
// -------------------------------------------------
unsigned int cubeVAO = 0;
unsigned int cubeVBO = 0;
void renderCube()
{
    // initialize (if necessary)
    if (cubeVAO == 0)
    {
        float vertices[] = {
            // back face
            -1.0f, -1.0f, -1.0f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f, // bottom-left
             1.0f,  1.0f, -1.0f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f, // top-right
             1.0f, -1.0f, -1.0f,  0.0f,  0.0f, -1.0f, 1.0f, 0.0f, // bottom-right         
             1.0f,  1.0f, -1.0f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f, // top-right
            -1.0f, -1.0f, -1.0f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f, // bottom-left
            -1.0f,  1.0f, -1.0f,  0.0f,  0.0f, -1.0f, 0.0f, 1.0f, // top-left
            // front face
            -1.0f, -1.0f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f, 0.0f, // bottom-left
             1.0f, -1.0f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f, 0.0f, // bottom-right
             1.0f,  1.0f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f, 1.0f, // top-right
             1.0f,  1.0f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f, 1.0f, // top-right
            -1.0f,  1.0f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f, 1.0f, // top-left
            -1.0f, -1.0f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f, 0.0f, // bottom-left
            // left face
            -1.0f,  1.0f,  1.0f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-right
            -1.0f,  1.0f, -1.0f, -1.0f,  0.0f,  0.0f, 1.0f, 1.0f, // top-left
            -1.0f, -1.0f, -1.0f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-left
            -1.0f, -1.0f, -1.0f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-left
            -1.0f, -1.0f,  1.0f, -1.0f,  0.0f,  0.0f, 0.0f, 0.0f, // bottom-right
            -1.0f,  1.0f,  1.0f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-right
            // right face
             1.0f,  1.0f,  1.0f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-left
             1.0f, -1.0f, -1.0f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-right
             1.0f,  1.0f, -1.0f,  1.0f,  0.0f,  0.0f, 1.0f, 1.0f, // top-right         
             1.0f, -1.0f, -1.0f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f, // bottom-right
             1.0f,  1.0f,  1.0f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f, // top-left
             1.0f, -1.0f,  1.0f,  1.0f,  0.0f,  0.0f, 0.0f, 0.0f, // bottom-left     
            // bottom face
            -1.0f, -1.0f, -1.0f,  0.0f, -1.0f,  0.0f, 0.0f, 1.0f, // top-right
             1.0f, -1.0f, -1.0f,  0.0f, -1.0f,  0.0f, 1.0f, 1.0f, // top-left
             1.0f, -1.0f,  1.0f,  0.0f, -1.0f,  0.0f, 1.0f, 0.0f, // bottom-left
             1.0f, -1.0f,  1.0f,  0.0f, -1.0f,  0.0f, 1.0f, 0.0f, // bottom-left
            -1.0f, -1.0f,  1.0f,  0.0f, -1.0f,  0.0f, 0.0f, 0.0f, // bottom-right
            -1.0f, -1.0f, -1.0f,  0.0f, -1.0f,  0.0f, 0.0f, 1.0f, // top-right
            // top face
            -1.0f,  1.0f, -1.0f,  0.0f,  1.0f,  0.0f, 0.0f, 1.0f, // top-left
             1.0f,  1.0f , 1.0f,  0.0f,  1.0f,  0.0f, 1.0f, 0.0f, // bottom-right
             1.0f,  1.0f, -1.0f,  0.0f,  1.0f,  0.0f, 1.0f, 1.0f, // top-right     
             1.0f,  1.0f,  1.0f,  0.0f,  1.0f,  0.0f, 1.0f, 0.0f, // bottom-right
            -1.0f,  1.0f, -1.0f,  0.0f,  1.0f,  0.0f, 0.0f, 1.0f, // top-left
            -1.0f,  1.0f,  1.0f,  0.0f,  1.0f,  0.0f, 0.0f, 0.0f  // bottom-left        
        };
        glGenVertexArrays(1, &cubeVAO);
        glGenBuffers(1, &cubeVBO);
        // fill buffer
        glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        // link vertex attributes
        glBindVertexArray(cubeVAO);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
    // render Cube
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window, Shader *screenshader)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime*3);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime*3);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime*3);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime*3);

    if (glfwGetKey(window, GLFW_KEY_F1) == GLFW_PRESS)
        screenshader->setInt("filter", Filter::DEFAULT);
    if (glfwGetKey(window, GLFW_KEY_F2) == GLFW_PRESS)
        screenshader->setInt("filter", Filter::SHARPEN);
    if (glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS)
        screenshader->setInt("filter", Filter::BLUR);
    if (glfwGetKey(window, GLFW_KEY_F4) == GLFW_PRESS)
        screenshader->setInt("filter", Filter::UNSHARP);
    if (glfwGetKey(window, GLFW_KEY_F5) == GLFW_PRESS)
        screenshader->setInt("filter", Filter::EDGE);
    if (glfwGetKey(window, GLFW_KEY_F6) == GLFW_PRESS)
        screenshader->setInt("filter", Filter::INVERT);
    if (glfwGetKey(window, GLFW_KEY_F7) == GLFW_PRESS)
        screenshader->setInt("filter", Filter::GRAY);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

// utility function for loading a 2D texture from file
// ---------------------------------------------------
unsigned int loadTexture(char const * path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}

// loads a cubemap texture from 6 individual texture faces
// order:
// +X (right)
// -X (left)
// +Y (top)
// -Y (bottom)
// +Z (front) 
// -Z (back)
// -------------------------------------------------------
unsigned int loadCubemap(std::vector<std::string> faces)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrComponents;
    for (unsigned int i = 0; i < faces.size(); i++)
    {
        unsigned char *data = stbi_load(faces[i].c_str(), &width, &height, &nrComponents, 0);
        if (data)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
        }
        else
        {
            std::cout << "Cubemap texture failed to load at path: " << faces[i] << std::endl;
            stbi_image_free(data);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}

