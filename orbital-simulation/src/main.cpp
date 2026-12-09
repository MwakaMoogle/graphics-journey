/*
 * Module: CS51012 - GPU Programming and real-time rendering
 * Assignment: Individual Program
 * File: main.cpp
 * Description: Application entry point. Handles GLFW window initialisation,
 *              input polling, the main render loop, and multipass
 *              rendering pipeline for the orbital simulation
 */

#include <cstdio>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include <Shader.hpp>
#include <Sphere.hpp>
#include <Planet.hpp>
#include <Camera.hpp>
#include <Light.hpp>
#include <SolarSystem.hpp>
#include <Skybox.hpp>
#include <Circle.hpp>
#include <Model.hpp>
#include <AsteroidBelt.hpp>


#include <glm/glm.hpp>
#include <vector>

// Funciton prototypes
GLFWwindow* initialiseAPI();
void processInput(GLFWwindow* window, SolarSystem* solarSystem);
void framebufferSizeCallback(GLFWwindow* window, int width, int height);
void displayFPS(GLFWwindow* window, float currentFrame);
void mouseCallback(GLFWwindow* window, double xPosIn, double yPosIn);
glm::vec3 normaliseRGB(glm::vec3 rgbValue);

// Window dimensions
unsigned int scr_width = 1024;
unsigned int scr_height = 768;
bool isFullscreen = false;
int windowedX = 100, windowedY = 100;
int windowedWidth = 1024, windowedHeight = 768;

// Time and Frames
float deltaTime = 0.0f; // Time between current and last frame
float lastFrame = 0.0f; // Time of last frame
int nbFrames = 0;
float lastTime = 0.0f;

const float DEFAULT_SIM_SPEED = 0.1f;
float simulationSpeed = DEFAULT_SIM_SPEED;

// Camera
Camera camera(glm::vec3(0.0f, 20.0f, 55.0f));
float lastX = scr_width / 2.0f;
float lastY = scr_height / 2.0f;
bool firstMouse = true;

// Celestial Bodies
const std::vector<std::string> bodyNames {
    "Sun",
    "Mercury",
    "Venus",
    "Earth",
    "Mars",
    "Jupiter",
    "Saturn",
    "Uranus",
    "Neptune"
};
int currentBody = 0;
int followBody = -1; // -1 = free camera
int lastBody = 3; // Defulats to Earth
int shadowBody = 3; // defaults tot Earth
glm::vec3 lastFollowedPos(0.0f);

// Show orbits
bool showOrbits = false;

// Colours
const glm::vec3 earthBlue = normaliseRGB(glm::vec3(40.0f, 122.0f, 184.0f));
const glm::vec3 moonGrey = normaliseRGB(glm::vec3(207.0f, 234.0f, 233.0f));
const glm::vec3 brightSun = normaliseRGB(glm::vec3(254.0f, 211.0f, 60.0f));
const glm::vec3 starlightBlue = normaliseRGB(glm::vec3(38.0f, 132.0f, 255.0f));
const glm::vec3 fireryOrange = normaliseRGB(glm::vec3(232.0f, 86.0f, 7.0f));
const glm::vec3 sunLight = normaliseRGB(glm::vec3(255.0f, 255.0f, 224.0f));

// Main funciton
int main() {
    // Setup window and OpenGl context
    GLFWwindow* window = initialiseAPI();
    if (!window) {
        return -1;
    }

    // Load Shaders
    Shader orbitalShader("../assets/shaders/orbital.vert", "../assets/shaders/orbital.frag");
    Shader phongShader("../assets/shaders/phong.vert", "../assets/shaders/phong.frag");
    Shader starShader("../assets/shaders/star.vert", "../assets/shaders/star.frag");
    Shader coronaShader("../assets/shaders/corona.vert", "../assets/shaders/corona.frag");
    Shader ringShader("../assets/shaders/phong.vert", "../assets/shaders/ring.frag");
    Shader skyboxShader("../assets/shaders/skybox.vert", "../assets/shaders/skybox.frag");
    Shader asteroidShader("../assets/shaders/asteroid.vert", "../assets/shaders/phong.frag");
    Shader cloudShader("../assets/shaders/phong.vert", "../assets/shaders/clouds.frag");
    Shader shadowShader("../assets/shaders/shadow.vert", "../assets/shaders/shadow.frag");

    // Load Models
    Model rockModel("../assets/models/rock/rock_low.obj"); 
    
    
    // Lights
    PointLight sun;

    
    // Initialise Solar System
    Sphere sphereGeometry(64, 64);
    Circle ringGeometry(64, 1.2f, 2.3f);
    SolarSystem solarSystem(&sphereGeometry, &ringGeometry, rockModel);

    // SKybox
    // https://jaxry.github.io/panorama-to-cubemap/
    std::vector<std::string> skyboxFaces = {
        "../assets/textures/skybox/px.png",
        "../assets/textures/skybox/nx.png",
        "../assets/textures/skybox/py.png",
        "../assets/textures/skybox/ny.png",
        "../assets/textures/skybox/pz.png",
        "../assets/textures/skybox/nz.png"
    };
    Skybox skybox(skyboxFaces);

    // Enable Depth Testing
    glEnable(GL_DEPTH_TEST);

    // Shadow Mapping - https://learnopengl.com/Advanced-Lighting/Shadows/Shadow-Mapping]
    unsigned int depthMapFBO;
    glGenFramebuffers(1, &depthMapFBO);

    const unsigned int shadowWidth = 8192, shadowHeight = 8192;
    
    unsigned int depthMap;
    glGenTextures(1, &depthMap);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, shadowWidth, shadowHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    float borderColour[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColour);

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);  

    // Render loop
    while (!glfwWindowShouldClose(window)) {
        // Calculate Delta time 
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Display FPS
        displayFPS(window, currentFrame);

        // Input
        processInput(window, &solarSystem);


        // Clear screen 
        glClearColor(0.05f, 0.05f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        glEnable(GL_CULL_FACE);
        // Update
        float scaledDelta = deltaTime * simulationSpeed;
        solarSystem.update(scaledDelta);

        if (followBody != -1) {
            glm::vec3 currentPos = solarSystem.getBodyPosition(bodyNames[followBody]);
            camera.position += (currentPos - lastFollowedPos);
            lastFollowedPos = currentPos;
        }

        sun.position = solarSystem.getSunPosition();
        sun.colour = sunLight;

        // Build lightSpaceMatrix aimed at the followed planet (defaults to Earth)
        glm::vec3 shadowTarget = solarSystem.getBodyPosition(bodyNames[shadowBody]);        
        float shadwowExtent = 30.0f; // shadowWindow 
        glm::vec3 lightDir = glm::normalize(shadowTarget - sun.position);
        glm::vec3 lightPos = shadowTarget - lightDir * 20.0f;

        glm::mat4 lightView = glm::lookAt(lightPos, shadowTarget, glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 lightProjection = glm::ortho(-shadwowExtent, shadwowExtent, -shadwowExtent, shadwowExtent, 1.0f, (shadwowExtent * 2.0f) + 15.0f); //  24x24 window on the shadow target
        glm::mat4 lightSpaceMatrix = lightProjection * lightView;

        // Render scene depth from the Sun's perspective
        glViewport(0, 0, shadowWidth, shadowHeight);
        glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
        glClear(GL_DEPTH_BUFFER_BIT);

        shadowShader.use();
        shadowShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
        solarSystem.drawPlanets(shadowShader);

        // Reset framebuffer and viewport for the main camera pass
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, scr_width, scr_height);
        
        // Camera/View and Projection Matrices
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)scr_width / (float)scr_height, 0.5f, 1500.0f);
        glm::mat4 view = camera.getViewMatrix();
        glm::mat4 skyboxView = glm::mat4(glm::mat3(view));
    
        // Draw unlit objects
        starShader.use(); 
        starShader.setMat4("projection", projection);
        starShader.setMat4("view", view);
        starShader.setVec3("viewPos", camera.position);
        solarSystem.drawSun(starShader);

        // Draw lit objects
        phongShader.use();
        phongShader.setMat4("projection", projection);
        phongShader.setMat4("view", view);
        phongShader.setVec3("viewPos", camera.position);
        phongShader.setInt("numLights", 1);
        phongShader.setVec3("lights[0].position", sun.position);
        phongShader.setVec3("lights[0].colour", sun.colour);
        
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        phongShader.setInt("shadowMap", 3);
        phongShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);

        solarSystem.drawPlanets(phongShader);

        asteroidShader.use();
        asteroidShader.setMat4("projection", projection);
        asteroidShader.setMat4("view", view);
        asteroidShader.setVec3("viewPos", camera.position);
        asteroidShader.setInt("numLights", 1);
        asteroidShader.setVec3("lights[0].position", sun.position);
        asteroidShader.setVec3("lights[0].colour", sun.colour);
        solarSystem.drawAsteroidBelt(asteroidShader);

        // Skybox
        glDepthFunc(GL_LEQUAL);
        skyboxShader.use();
        skyboxShader.setMat4("view", skyboxView);
        skyboxShader.setMat4("projection", projection);
        skybox.draw(skyboxShader);
        glDepthFunc(GL_LESS);
        
        // Draw transparent objects
        glEnable(GL_BLEND);                 // Turn blending on
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);              // Disable depth writing
        
        cloudShader.use();
        cloudShader.setMat4("projection", projection);
        cloudShader.setMat4("view", view);
        cloudShader.setVec3("viewPos", camera.position);
        cloudShader.setInt("numLights", 1);
        cloudShader.setVec3("lights[0].position", sun.position);
        cloudShader.setVec3("lights[0].colour", sun.colour);
        solarSystem.drawEarthClourds(cloudShader); 

        phongShader.use();
        phongShader.setMat4("projection", projection);
        phongShader.setMat4("view", view);
        phongShader.setVec3("viewPos", camera.position);
        phongShader.setInt("numLights", 1);
        phongShader.setVec3("lights[0].position", sun.position);
        phongShader.setVec3("lights[0].colour", sun.colour);
        solarSystem.drawVenusAtmosphere(phongShader);

        if (showOrbits) {
            orbitalShader.use();
            orbitalShader.setMat4("projection", projection);
            orbitalShader.setMat4("view", view);
            solarSystem.drawOrbitalLine(orbitalShader);
        }


        glDisable(GL_CULL_FACE);       

        ringShader.use();
        ringShader.setMat4("projection", projection);
        ringShader.setMat4("view", view);
        ringShader.setVec3("viewPos", camera.position);
        ringShader.setInt("numLights", 1);
        ringShader.setVec3("lights[0].position", sun.position);
        ringShader.setVec3("lights[0].colour", sun.colour);


        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        ringShader.setInt("shadowMap", 3);
        ringShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);

        solarSystem.drawRing(ringShader);

        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        
        coronaShader.use();
        coronaShader.setMat4("projection", projection);
        coronaShader.setMat4("view", view);
        coronaShader.setVec3("viewPos", camera.position);
        solarSystem.drawCorona(coronaShader);

        glDepthMask(GL_TRUE);               // Re-enable depth writing
        glDisable(GL_BLEND);                // Turn blending off 

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Clean up
    glfwTerminate();
    return 0;
}

// Initialisation window
GLFWwindow* initialiseAPI() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialise GLFW\n";
        return nullptr;
    }
    
    // Configure for OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    // Create the window
    GLFWwindow* window = glfwCreateWindow(scr_width, scr_height, "OpenGL Orbital Simulation", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return nullptr;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouseCallback);
   
    // Load GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialise GLAD\n";
        return nullptr;
    }

    return window;
}

// Process input (Continuos Polling)
void processInput(GLFWwindow* window, SolarSystem* solarSystem) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    // Camera movement
    bool moved = false;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camera.processMovement(0, deltaTime);
        moved = true;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.processMovement(1, deltaTime);
        moved = true;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.processMovement(2, deltaTime);
        moved = true;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.processMovement(3, deltaTime);
        moved = true;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        camera.processMovement(4, deltaTime);
        moved = true;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        camera.processMovement(5, deltaTime);
        moved = true;
    } 
    if (moved) followBody = - 1;
    
    // Lock onto the next planet tab
    static bool tabWasPressed = false;
    bool tabIsPressed = glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS;
    if (tabIsPressed && !tabWasPressed) {
        followBody = currentBody; 
        lastBody = currentBody;
        if (currentBody > 0) {
            shadowBody = currentBody;
        }

        glm::vec3 pos = solarSystem->getBodyPosition(bodyNames[followBody]);
        float radius = solarSystem->getBodyScale(bodyNames[followBody]).x;
        camera.goToObject(pos, radius);
        lastFollowedPos = pos;

        currentBody = (currentBody + 1) % bodyNames.size();
    }
    tabWasPressed = tabIsPressed;

    // Toggle between Planet folow and Free cam (F)
    static bool fWasPressed = false;
    bool fIsPressed = glfwGetKey(window,GLFW_KEY_F) == GLFW_PRESS;
    if (fIsPressed && !fWasPressed) {
        if (followBody != -1) {
            followBody = -1; // switch to free cam
        } else {
            followBody = lastBody;
            lastFollowedPos = solarSystem->getBodyPosition(bodyNames[followBody]);
        }
    }
    fWasPressed = fIsPressed;

    // Toggle Fullscreen (F11)
    static bool f11WasPressed = false;
    bool f11IsPressed = glfwGetKey(window, GLFW_KEY_F11) == GLFW_PRESS;
    if (f11IsPressed && !f11WasPressed) {
        isFullscreen = !isFullscreen;

        if (isFullscreen) {
            // Save current windowed position and size before switching
            glfwGetWindowPos(window, &windowedX, &windowedY);
            glfwGetWindowSize(window, &windowedWidth, &windowedHeight);

            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);
            glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        } else {
            // Restore previous windowed position and size
            glfwSetWindowMonitor(window, nullptr, windowedX, windowedY, windowedWidth, windowedHeight, GLFW_DONT_CARE);
        }

        // Prevent a sudden camera jump from the cursor recentering on resize
        firstMouse = true;
    }
    f11WasPressed = f11IsPressed;
   
    // toggle show orbits
    static bool oWasPressed = false;
    bool oIsPressed = glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS;
    if (oIsPressed && !oWasPressed) {
        printf("Presed O!!!!!");
        showOrbits = !showOrbits;
    }
    oWasPressed = oIsPressed;


    // Time Scale Controls
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        simulationSpeed += 0.1f * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        simulationSpeed -= 0.1f * deltaTime;
        if (simulationSpeed < 0.0f) simulationSpeed = 0.0f; // Stops time from goin backward
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        simulationSpeed = DEFAULT_SIM_SPEED;
    }

    // Cycle simulation speed
    static int speedMultiplier = 1;
    static bool shiftWasPressed = false;
    bool shiftIsPressed = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS;
    if (shiftIsPressed && !shiftWasPressed) {
        speedMultiplier = (speedMultiplier % 8) + 1;
        simulationSpeed = DEFAULT_SIM_SPEED * speedMultiplier;
    }
    shiftWasPressed = shiftIsPressed;


}

// Callback for window resising
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    scr_width = width;
    scr_height = height > 0 ? height : 1; // Prevents division by 0, if window is minimised
}

// Calculate and display FPS
void displayFPS(GLFWwindow* window, float currentFrame) {
    nbFrames++;
    if (currentFrame - lastTime >= 1.0f) {
        char speedStr[10];
        snprintf(speedStr, sizeof(speedStr), "%.1fx", simulationSpeed / DEFAULT_SIM_SPEED);

        std::string camMode = (followBody == -1) ? "Free Cam" : "Follow: " + bodyNames[followBody];
        std::string title = "OpenGL Orbital Simulation - FPS: " + std::to_string(nbFrames) + " | Speed: " + speedStr + " | " + camMode;
        glfwSetWindowTitle(window, title.c_str());
        nbFrames = 0;
        lastTime = currentFrame;
    }
}

// Feeds the mouse offsets to the camera
void mouseCallback(GLFWwindow* window, double xPosIn, double yPosIn) {
    float xPos = static_cast<float>(xPosIn);
    float yPos = static_cast<float>(yPosIn);

    if (firstMouse) {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }

    float xOffset = xPos - lastX;
    float yOffset = lastY - yPos;

    lastX = xPos;
    lastY = yPos;

    camera.processMouseMovement(xOffset, yOffset);
}

// Normalises RGB values
glm::vec3 normaliseRGB(glm::vec3 rgbValue) {
    return rgbValue / 255.0f;
};
