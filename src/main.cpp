#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#elif defined(__linux__)
#include <unistd.h>
#endif

#include "ShaderProgram.h"
#include "Texture.h"

namespace fs = std::filesystem;

namespace {

constexpr const char* kAppTitle = "SDF House 3D";
float g_width = 1024.0f;
float g_height = 768.0f;

bool g_leftMouseDown = false;
bool g_firstMouse = true;
float g_lastX = g_width * 0.5f;
float g_lastY = g_height * 0.5f;

const glm::vec3 kInitialCameraPos(0.0f, 2.5f, 12.0f);
const glm::vec3 kInitialOrbitTarget(0.0f, 1.0f, 0.0f);
constexpr float kInitialYaw = -90.0f;
constexpr float kInitialPitch = 0.0f;

glm::vec3 g_cameraPos = kInitialCameraPos;
glm::vec3 g_cameraFront(0.0f, 0.0f, -1.0f);
const glm::vec3 g_cameraUp(0.0f, 1.0f, 0.0f);
float g_yaw = kInitialYaw;
float g_pitch = kInitialPitch;
float g_cameraSpeed = 4.5f;
float g_mouseSensitivity = 0.1f;
float g_deltaTime = 0.0f;
float g_lastFrame = 0.0f;

bool g_orbitMode = true;
glm::vec3 g_orbitTarget = kInitialOrbitTarget;
float g_orbitRadius = glm::length(kInitialCameraPos - kInitialOrbitTarget);

std::unordered_map<std::string, std::unique_ptr<Texture>> g_textures;

GLint g_uTimeLoc = -1;
GLint g_uResolutionLoc = -1;
GLint g_uMouseLoc = -1;
GLint g_uCameraPosLoc = -1;
GLint g_uCameraDirLoc = -1;
GLuint g_shaderProgram = 0;

fs::path getExecutableDir() {
#ifdef _WIN32
    char buffer[MAX_PATH] = {};
    DWORD len = GetModuleFileNameA(nullptr, buffer, MAX_PATH);
    if (len > 0 && len < MAX_PATH) {
        return fs::path(buffer).parent_path();
    }
#elif defined(__linux__)
    char buffer[4096] = {};
    ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (len > 0) {
        buffer[len] = '\0';
        return fs::path(buffer).parent_path();
    }
#endif
    return fs::current_path();
}

std::string resolveAssetPath(const std::string& relativePath) {
    fs::path rel(relativePath);
    if (fs::exists(rel)) {
        return rel.string();
    }
    fs::path exeDir = getExecutableDir();
    fs::path nextToExe = exeDir / rel;
    if (fs::exists(nextToExe)) {
        return nextToExe.string();
    }
    fs::path parentOfExe = exeDir.parent_path() / rel;
    if (fs::exists(parentOfExe)) {
        return parentOfExe.string();
    }
    return relativePath;
}

void updateWindowTitle(GLFWwindow* window) {
    std::ostringstream ss;
    ss << kAppTitle << " [" << (g_orbitMode ? "Orbit" : "Free") << "]";
    glfwSetWindowTitle(window, ss.str().c_str());
}

void updateCameraFront() {
    if (g_pitch > 89.0f) g_pitch = 89.0f;
    if (g_pitch < -89.0f) g_pitch = -89.0f;

    glm::vec3 direction;
    direction.x = std::cos(glm::radians(g_yaw)) * std::cos(glm::radians(g_pitch));
    direction.y = std::sin(glm::radians(g_pitch));
    direction.z = std::sin(glm::radians(g_yaw)) * std::cos(glm::radians(g_pitch));
    g_cameraFront = glm::normalize(direction);

    if (g_orbitMode) {
        g_cameraPos = g_orbitTarget - g_cameraFront * g_orbitRadius;
    }
}

void resetCamera(GLFWwindow* window) {
    g_orbitTarget = kInitialOrbitTarget;
    g_cameraPos = kInitialCameraPos;
    g_yaw = kInitialYaw;
    g_pitch = kInitialPitch;
    g_orbitRadius = glm::length(kInitialCameraPos - kInitialOrbitTarget);
    updateCameraFront();
    updateWindowTitle(window);
}

void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    } else if (key == GLFW_KEY_O && action == GLFW_PRESS) {
        g_orbitMode = !g_orbitMode;
        g_orbitRadius = std::max(0.5f, glm::length(g_cameraPos - g_orbitTarget));
        updateWindowTitle(window);
    } else if (key == GLFW_KEY_R && action == GLFW_PRESS) {
        resetCamera(window);
    }
}

void updateMouseUniform(double xpos, double ypos) {
    if (g_uMouseLoc < 0 || g_shaderProgram == 0) {
        return;
    }
    float mouseX = static_cast<float>(xpos);
    float mouseY = g_height - static_cast<float>(ypos);
    glUseProgram(g_shaderProgram);
    if (g_leftMouseDown) {
        glUniform4f(g_uMouseLoc, mouseX, mouseY, mouseX, mouseY);
    } else {
        glUniform4f(g_uMouseLoc, mouseX, mouseY, 0.0f, 0.0f);
    }
}

void processInput(GLFWwindow* window) {
    float speed = g_cameraSpeed * g_deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        speed *= 4.0f;
    }

    glm::vec3 right = glm::normalize(glm::cross(g_cameraFront, g_cameraUp));
    if (!g_orbitMode) {
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) g_cameraPos += speed * g_cameraFront;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) g_cameraPos -= speed * g_cameraFront;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) g_cameraPos -= right * speed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) g_cameraPos += right * speed;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) g_cameraPos += g_cameraUp * speed;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) g_cameraPos -= g_cameraUp * speed;
    } else {
        glm::vec3 forwardXZ(g_cameraFront.x, 0.0f, g_cameraFront.z);
        if (glm::length(forwardXZ) > 1e-4f) {
            forwardXZ = glm::normalize(forwardXZ);
        }
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) g_orbitTarget += forwardXZ * speed;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) g_orbitTarget -= forwardXZ * speed;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) g_orbitTarget -= right * speed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) g_orbitTarget += right * speed;
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) g_orbitTarget += g_cameraUp * speed;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) g_orbitTarget -= g_cameraUp * speed;
    }

    float rotSpeed = 60.0f * g_deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) g_yaw -= rotSpeed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) g_yaw += rotSpeed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) g_pitch += rotSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) g_pitch -= rotSpeed;

    updateCameraFront();
}

void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
    bool rotating = (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS);
    if (rotating) {
        if (g_firstMouse) {
            g_lastX = static_cast<float>(xpos);
            g_lastY = static_cast<float>(ypos);
            g_firstMouse = false;
        }
        float xoffset = (static_cast<float>(xpos) - g_lastX) * g_mouseSensitivity;
        float yoffset = (g_lastY - static_cast<float>(ypos)) * g_mouseSensitivity;
        g_lastX = static_cast<float>(xpos);
        g_lastY = static_cast<float>(ypos);

        g_yaw += xoffset;
        g_pitch += yoffset;
        updateCameraFront();
    } else {
        g_firstMouse = true;
    }

    updateMouseUniform(xpos, ypos);
}

void mouseButtonCallback(GLFWwindow* /*window*/, int button, int action, int /*mods*/) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        g_leftMouseDown = (action == GLFW_PRESS);
        g_firstMouse = true;
    } else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        g_firstMouse = true;
    }
}

void scrollCallback(GLFWwindow* /*window*/, double /*xoffset*/, double yoffset) {
    constexpr float kZoomSpeed = 2.5f;
    if (!g_orbitMode) {
        g_cameraPos += g_cameraFront * static_cast<float>(yoffset) * kZoomSpeed;
    } else {
        g_orbitRadius = std::max(0.5f, g_orbitRadius - static_cast<float>(yoffset) * kZoomSpeed);
        g_cameraPos = g_orbitTarget - g_cameraFront * g_orbitRadius;
    }
}

void windowSizeCallback(GLFWwindow* /*window*/, int width, int height) {
    if (width <= 0 || height <= 0) {
        return;
    }
    g_width = static_cast<float>(width);
    g_height = static_cast<float>(height);
    if (g_uResolutionLoc >= 0 && g_shaderProgram != 0) {
        glUseProgram(g_shaderProgram);
        glUniform3f(g_uResolutionLoc, g_width, g_height, 0.0f);
    }
}

void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height) {
    if (width > 0 && height > 0) {
        glViewport(0, 0, width, height);
    }
}

void errorCallback(int error, const char* description) {
    std::fprintf(stderr, "GLFW error %d: %s\n", error, description ? description : "(null)");
}

void loadAllTextures(GLuint program, int startUnit = 2) {
    struct TexEntry {
        std::string key;
        std::string relPath;
        std::string uniformTex;
        std::string uniformUse;
        std::string uniformScale;
        float scaleValue;
        bool flip;
    };

    const std::vector<TexEntry> entries = {
        {"stool",    "resources/textures/stool.jpeg",   "u_tex_stool",    "u_useTex_stool",    "u_scale_stool", 1.0f, false},
        {"box",      "resources/textures/box.png",      "u_tex_box",      "u_useTex_box",      "u_scale_box",   1.0f, false},
        {"fridge",   "resources/textures/fridge.jpg",   "u_tex_fridge",   "u_useTex_fridge",   "",              1.0f, false},
        {"stove",    "resources/textures/stove.jpg",    "u_tex_stove",    "u_useTex_stove",    "",              1.0f, false},
        {"sink",     "resources/textures/sink.jpg",     "u_tex_sink",     "u_useTex_sink",     "",              1.0f, false},
        {"cabinet",  "resources/textures/cabinet.jpg",  "u_tex_cabinet",  "u_useTex_cabinet",  "",              1.0f, false},
        {"vanity",   "resources/textures/vanity.jpg",   "u_tex_vanity",   "u_useTex_vanity",   "",              1.0f, false},
        {"bed",      "resources/textures/bed.jpg",      "u_tex_bed",      "u_useTex_bed",      "",              1.0f, false},
        {"wardrobe", "resources/textures/wardrobe.jpg", "u_tex_wardrobe", "u_useTex_wardrobe", "",              1.0f, false},
        {"gas",      "resources/textures/gas.jpg",      "u_tex_gas",      "u_useTex_gas",      "",              1.0f, false},
    };

    // Load all textures first on unit 0 so creating one texture never overwrites another unit.
    for (const auto& e : entries) {
        g_textures[e.key] = std::make_unique<Texture>(resolveAssetPath(e.relPath), e.flip);
    }

    int unit = startUnit;
    for (const auto& e : entries) {
        const auto& tex = g_textures[e.key];
        bool valid = tex && tex->isValid();
        if (valid) {
            tex->bind(static_cast<unsigned int>(unit));
            GLint loc = glGetUniformLocation(program, e.uniformTex.c_str());
            if (loc >= 0) {
                glUniform1i(loc, unit);
            }
            unit++;
        }
        GLint useLoc = glGetUniformLocation(program, e.uniformUse.c_str());
        if (useLoc >= 0) {
            glUniform1i(useLoc, valid ? 1 : 0);
        }
        if (!e.uniformScale.empty()) {
            GLint scaleLoc = glGetUniformLocation(program, e.uniformScale.c_str());
            if (scaleLoc >= 0) {
                glUniform1f(scaleLoc, e.scaleValue);
            }
        }
    }
}

}  // namespace

int main() {
    glfwSetErrorCallback(errorCallback);

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW." << std::endl;
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(
        static_cast<int>(g_width),
        static_cast<int>(g_height),
        kAppTitle,
        nullptr,
        nullptr
    );
    if (!window) {
        std::cerr << "Failed to create GLFW window." << std::endl;
        glfwTerminate();
        return 1;
    }

    updateWindowTitle(window);

    glfwSetKeyCallback(window, keyCallback);
    glfwSetCursorPosCallback(window, cursorPositionCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetInputMode(window, GLFW_STICKY_MOUSE_BUTTONS, GLFW_TRUE);
    glfwSetWindowSizeCallback(window, windowSizeCallback);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    GLenum glewErr = glewInit();
    if (glewErr != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW: " << glewGetErrorString(glewErr) << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }
    std::cout << "OpenGL " << glGetString(GL_VERSION) << " (" << glGetString(GL_RENDERER) << ")" << std::endl;

    int fbWidth = 0;
    int fbHeight = 0;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    if (fbWidth > 0 && fbHeight > 0) {
        glViewport(0, 0, fbWidth, fbHeight);
    }

    const float positions[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
         1.0f,  1.0f,
        -1.0f,  1.0f
    };

    const unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    GLuint vao = 0;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    GLuint vbo = 0;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    GLuint ibo = 0;
    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    const std::vector<std::string> modulePaths = {
        resolveAssetPath("shaders/common.glsl"),
        resolveAssetPath("shaders/house_module.glsl"),
        resolveAssetPath("shaders/objects_common.glsl"),
        resolveAssetPath("shaders/fridge_module.glsl"),
        resolveAssetPath("shaders/stove_module.glsl"),
        resolveAssetPath("shaders/sink_module.glsl"),
        resolveAssetPath("shaders/cabinet_module.glsl"),
        resolveAssetPath("shaders/vanity_module.glsl"),
        resolveAssetPath("shaders/bed_module.glsl"),
        resolveAssetPath("shaders/wardrobe_module.glsl"),
        resolveAssetPath("shaders/gas_module.glsl"),
        resolveAssetPath("shaders/stool_module.glsl"),
        resolveAssetPath("shaders/box_module.glsl"),
        resolveAssetPath("shaders/house_texture.glsl")
    };

    auto program = std::make_unique<ShaderProgram>(
        resolveAssetPath("shaders/vertex.glsl"),
        modulePaths,
        resolveAssetPath("shaders/scene_main.glsl")
    );
    if (program->getID() == 0) {
        std::cerr << "Failed to create shader program." << std::endl;
        glDeleteBuffers(1, &ibo);
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    g_shaderProgram = program->getID();
    glUseProgram(g_shaderProgram);

    loadAllTextures(g_shaderProgram, 2);

    g_uTimeLoc = glGetUniformLocation(g_shaderProgram, "iTime");
    g_uResolutionLoc = glGetUniformLocation(g_shaderProgram, "iResolution");
    g_uMouseLoc = glGetUniformLocation(g_shaderProgram, "iMouse");
    g_uCameraPosLoc = glGetUniformLocation(g_shaderProgram, "iCameraPos");
    g_uCameraDirLoc = glGetUniformLocation(g_shaderProgram, "iCameraDir");

    if (g_uMouseLoc >= 0) glUniform4f(g_uMouseLoc, 0.0f, 0.0f, 0.0f, 0.0f);
    if (g_uResolutionLoc >= 0) glUniform3f(g_uResolutionLoc, g_width, g_height, 0.0f);
    if (g_uTimeLoc >= 0) glUniform1f(g_uTimeLoc, 0.0f);
    if (g_uCameraPosLoc >= 0) glUniform3f(g_uCameraPosLoc, g_cameraPos.x, g_cameraPos.y, g_cameraPos.z);
    if (g_uCameraDirLoc >= 0) glUniform3f(g_uCameraDirLoc, g_cameraFront.x, g_cameraFront.y, g_cameraFront.z);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    g_lastFrame = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        g_deltaTime = std::min(currentFrame - g_lastFrame, 0.1f);
        g_lastFrame = currentFrame;

        processInput(window);

        glUseProgram(g_shaderProgram);
        if (g_uResolutionLoc >= 0) glUniform3f(g_uResolutionLoc, g_width, g_height, 0.0f);
        if (g_uTimeLoc >= 0) glUniform1f(g_uTimeLoc, currentFrame);
        if (g_uCameraPosLoc >= 0) glUniform3f(g_uCameraPosLoc, g_cameraPos.x, g_cameraPos.y, g_cameraPos.z);
        if (g_uCameraDirLoc >= 0) glUniform3f(g_uCameraDirLoc, g_cameraFront.x, g_cameraFront.y, g_cameraFront.z);
        if (g_uMouseLoc >= 0 && !g_leftMouseDown) {
            glUniform4f(g_uMouseLoc, 0.0f, 0.0f, 0.0f, 0.0f);
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    g_textures.clear();
    program.reset();
    glDeleteBuffers(1, &ibo);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
