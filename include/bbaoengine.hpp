#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <random>
#include <cmath>
#include <string>
#include <string_view>
#include <algorithm>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <box2d/box2d.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace console {
    inline void print(auto output, bool endline = true) {
        if (endline) {
            std::cout << output << std::endl;
        } else {
            std::cout << output;
        }
    }

    inline std::uniform_int_distribution<> randomInt(int min, int max) {
        std::uniform_int_distribution<> random(min, max);
        return random;
    }

    inline std::uniform_real_distribution<float> randomFloat(float min, float max) {
        std::uniform_real_distribution<float> random(min, max);
        return random;
    }

    inline float lerp(float a, float b, float t) {
        return a + t * (b - a);
    }
}

namespace physics {
    inline glm::vec2 gravity = glm::vec2(0.0f, -25.0f);

    inline b2WorldId createWorldId(glm::vec2 gravity) {
        b2WorldDef world = b2DefaultWorldDef();
        world.gravity = {gravity.x, gravity.y};
        b2WorldId worldId = b2CreateWorld(&world);

        return worldId;
    }

    inline b2WorldId worldId = createWorldId(gravity);

    inline b2BodyId createStaticBox(glm::vec2 pos, glm::vec2 halfScale, float angle, float bounce = 0.0f, float friction = 0.3f) {
        b2BodyDef body = b2DefaultBodyDef();
        body.position = {pos.x, pos.y};
        body.rotation = b2MakeRot(glm::radians(angle));
        b2BodyId bodyId = b2CreateBody(worldId, &body);

        b2Polygon bodyBox = b2MakeBox(halfScale.x, halfScale.y);
        b2ShapeDef bodyShape = b2DefaultShapeDef();
        bodyShape.material.friction = friction;
        bodyShape.material.restitution = bounce;
        b2CreatePolygonShape(bodyId, &bodyShape, &bodyBox);

        return bodyId;
    }

    inline b2BodyId createStaticCircle(glm::vec2 pos, float radius, float bounce = 0.0f, float friction = 0.3f) {
        b2BodyDef body = b2DefaultBodyDef();
        body.position = {pos.x, pos.y};
        b2BodyId bodyId = b2CreateBody(worldId, &body);

        b2Circle bodyCircle;
        bodyCircle.center = {0.0f, 0.0f};
        bodyCircle.radius = radius;

        b2ShapeDef bodyShape = b2DefaultShapeDef();
        bodyShape.material.friction = friction;
        bodyShape.material.restitution = bounce;
        b2CreateCircleShape(bodyId, &bodyShape, &bodyCircle);

        return bodyId;
    }

    inline glm::vec3 getPosAndAngle(b2BodyId bodyId) {
        b2Vec2 pos = b2Body_GetPosition(bodyId);
        float angle = b2Rot_GetAngle(b2Body_GetRotation(bodyId));

        return glm::vec3(pos.x, pos.y, angle);
    }

    inline b2Vec2 getVelocity(b2BodyId bodyId) {
        b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
        return velocity;
    }

    inline b2BodyId createDynamicBox(glm::vec2 pos, glm::vec2 halfScale, float angle, float bounce = 0.0f, float density = 1.0f, float friction = 0.3f) {
        b2BodyDef body = b2DefaultBodyDef();
        body.position = {pos.x, pos.y};
        body.rotation = b2MakeRot(glm::radians(angle));
        body.type = b2_dynamicBody;
        b2BodyId bodyId = b2CreateBody(worldId, &body);

        b2Polygon bodyBox = b2MakeBox(halfScale.x, halfScale.y);
        b2ShapeDef bodyShape = b2DefaultShapeDef();
        bodyShape.density = density;
        bodyShape.material.friction = friction;
        bodyShape.material.restitution = bounce;
        b2CreatePolygonShape(bodyId, &bodyShape, &bodyBox);

        return bodyId;
    }

    inline b2BodyId createDynamicCircle(glm::vec2 pos, float radius, float bounce = 0.0f, float density = 1.0f, float friction = 0.3f) {
        b2BodyDef body = b2DefaultBodyDef();
        body.position = {pos.x, pos.y};
        body.type = b2_dynamicBody;
        b2BodyId bodyId = b2CreateBody(worldId, &body);

        b2Circle bodyCircle;
        bodyCircle.center = {0.0f, 0.0f};
        bodyCircle.radius = radius;

        b2ShapeDef bodyShape = b2DefaultShapeDef();
        bodyShape.density = 1.0f;
        bodyShape.density = density;
        bodyShape.material.friction = friction;
        bodyShape.material.restitution = bounce;
        b2CreateCircleShape(bodyId, &bodyShape, &bodyCircle);

        return bodyId;
    }

    inline bool detectCollision(b2BodyId collider, b2BodyId collided, glm::vec2 fullColliderSize, glm::vec2 fullCollidedSize) {
        bool hasCollided = false;

        if (B2_ID_EQUALS(collider, collided)) return false;

        glm::vec2 colliderPos = glm::vec2(physics::getPosAndAngle(collider).x, physics::getPosAndAngle(collider).y);
        glm::vec2 collidedPos = glm::vec2(physics::getPosAndAngle(collided).x, physics::getPosAndAngle(collided).y);

        float halfWidth  = (fullColliderSize.x / 2.0f) + (fullCollidedSize.x / 2.0f);
        float halfHeight = (fullColliderSize.y / 2.0f) + (fullCollidedSize.y / 2.0f);

        if (colliderPos.x <= collidedPos.x + halfWidth && 
            colliderPos.x >= collidedPos.x - halfWidth &&
            colliderPos.y <= collidedPos.y + halfHeight &&
            colliderPos.y >= collidedPos.y - halfHeight) {
            hasCollided = true;
        } else {
            hasCollided = false;
        }
        return hasCollided;
    }
}

namespace presets {
    inline constexpr const char* vSource = R"(
        #version 330
        layout (location = 0) in vec3 pos;
        out vec2 localPos;

        uniform mat4 model;
        uniform mat4 projection;

        void main() {
            localPos = pos.xy;
            gl_Position = projection * model * vec4(pos, 1.0);
        }
    )";

    inline constexpr const char* fSource = R"(
        #version 330
        out vec4 fragColor;
        in vec2 localPos;

        uniform vec3 color;
        uniform int isCircle;

        void main() {
            float dist = length(localPos);
            if (dist > 0.5 && isCircle == 1) {
                discard;
            }
            fragColor = vec4(color, 1.0);
        }
    )";

    inline GLuint colorLoc;
    inline GLuint isCircleLoc;

    inline const std::vector<GLfloat> vertices = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        -0.5f, 0.5f, 0.0f,
        0.5f, 0.5f, 0.0f,
    };

    inline const std::vector<GLuint> indices = {
        0, 1, 2,
        1, 3, 2,
    };

    const float timeStep = 1.0f / 60.0f;
    const int subStepCount = 4;

}

struct Window {
    GLFWwindow* window = nullptr;
    GLuint VAO, VBO, EBO, shaderProgram;
    int bufferWidth, bufferHeight;
    glm::vec3 bgColor = glm::vec3(0.0f, 0.0f, 0.0f);

    glm::mat4 model, projection;
    GLuint modelLoc, projectionLoc;

    void getInputStyle_Instant(b2BodyId bodyId, float speed, glm::bvec4 allowedMovements = glm::bvec4(true, true, true, true)) {
        b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && allowedMovements.x) {
            velocity.y = speed;
        }

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS && allowedMovements.y) {
            velocity.x = -speed;
        }

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && allowedMovements.z) {
            velocity.y = -speed;
        }

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && allowedMovements.w) {
            velocity.x = speed;
        }

        if (glfwGetKey(window, GLFW_KEY_W) != GLFW_PRESS && glfwGetKey(window, GLFW_KEY_S) != GLFW_PRESS && (allowedMovements.x || allowedMovements.z)) {
            velocity.y = 0.0f;
        }

        if (glfwGetKey(window, GLFW_KEY_A) != GLFW_PRESS && glfwGetKey(window, GLFW_KEY_D) != GLFW_PRESS && (allowedMovements.y || allowedMovements.w)) {
            velocity.x = 0.0f;
        }
        b2Body_SetLinearVelocity(bodyId, velocity);
    }

    void getInputStyle_Brake(b2BodyId bodyId, float acceleration, glm::bvec4 allowedMovements = glm::bvec4(true, true, true, true)) {
        b2Vec2 velocity = b2Body_GetLinearVelocity(bodyId);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && allowedMovements.x) {
            velocity.y += acceleration;
        }

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS && allowedMovements.y) {
            velocity.x -= acceleration;
        }

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && allowedMovements.z) {
            velocity.y -= acceleration;
        }

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && allowedMovements.w) {
            velocity.x += acceleration;
        }

        if (glfwGetKey(window, GLFW_KEY_W) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_S) != GLFW_PRESS &&
            (allowedMovements.x || allowedMovements.z)) {
                if (std::abs(velocity.y) <= acceleration) {
                    velocity.y = 0.0f;
                } else if (velocity.y < 0) {
                    velocity.y += acceleration;
                } else {
                    velocity.y -= acceleration;
                }
        }

        if (glfwGetKey(window, GLFW_KEY_A) != GLFW_PRESS &&
            glfwGetKey(window, GLFW_KEY_D) != GLFW_PRESS &&
            (allowedMovements.y || allowedMovements.w)) {
                if (std::abs(velocity.x) <= acceleration) {
                    velocity.x = 0.0f;
                } else if (velocity.x < 0) {
                    velocity.x += acceleration;
                } else {
                    velocity.x -= acceleration;
                }
        }
        b2Body_SetLinearVelocity(bodyId, velocity);
    }

    void getStaticInput(b2BodyId bodyId, glm::vec2 halfSize, float speed, glm::bvec4 allowedMovements) {
        glm::vec3 staticPA = physics::getPosAndAngle(bodyId);
        glm::vec2 pos = glm::vec2(staticPA.x, staticPA.y);
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && allowedMovements.x) {
            pos.y += speed;
        }

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS && allowedMovements.y) {
            pos.x -= speed;
        }

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && allowedMovements.z) {
            pos.y -= speed;
        }

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && allowedMovements.w) {
            pos.x += speed;
        }

        if (pos.y >= 50.0f - halfSize.y) {
            pos.y = 50.0f - halfSize.y;
        } else if (pos.y <= -50.0f + halfSize.y) {
            pos.y = -50.0f + halfSize.y;
        }

        if (pos.x <= -50.0f + halfSize.x) {
            pos.x = -50.0f + halfSize.x;
        } else if (pos.x >= 50.0f - halfSize.x) {
            pos.x = 50.0f - halfSize.x;
        }

        b2Body_SetTransform(bodyId, {pos.x, pos.y}, b2Body_GetRotation(bodyId));
    }

    void setObjectBorders(b2BodyId bodyId, glm::vec2 halfSize, glm::vec2 threshold) {
        glm::vec2 pos = glm::vec2(physics::getPosAndAngle(bodyId).x, physics::getPosAndAngle(bodyId).y);

        if (pos.y >= threshold.y - halfSize.y) {
        pos.y = threshold.y - halfSize.y;
        } else if (pos.y <= -threshold.y + halfSize.y) {
        pos.y = -threshold.y + halfSize.y;
        }

        if (pos.x <= -threshold.x + halfSize.x) {
        pos.x = -threshold.x + halfSize.x;
        } else if (pos.x >= threshold.x - halfSize.x) {
        pos.x = threshold.x - halfSize.x;
        }
        b2Body_SetTransform(bodyId, {pos.x, pos.y}, b2Body_GetRotation(bodyId));
    }

    void setupShaders(const char* vSource, const char* fSource, const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices) {
        GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vShader, 1, &vSource, 0);
        glCompileShader(vShader);

        GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fShader, 1, &fSource, 0);
        glCompileShader(fShader);

        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vShader);
        glAttachShader(shaderProgram, fShader);
        glLinkProgram(shaderProgram);

        modelLoc = glGetUniformLocation(shaderProgram, "model");
        projectionLoc = glGetUniformLocation(shaderProgram, "projection");

        glDeleteShader(vShader);
        glDeleteShader(fShader);

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    void callPreliminaries(float timeStep, int subStepCount) {
        glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
        glViewport(0, 0, bufferWidth, bufferHeight);
        glfwPollEvents();
        glClearColor(bgColor.x, bgColor.y, bgColor.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        b2World_Step(physics::worldId, timeStep, subStepCount);
    }

    void setupMatrices(glm::vec2 pos, glm::vec2 scale, float angle) {
        float aspectRatio = (float)bufferWidth / (float)bufferHeight;
        float viewHeight = 50.0f;
        float viewWidth = viewHeight * aspectRatio;

        model = glm::mat4(1.0f);
        projection = glm::ortho(-viewWidth, viewWidth, -viewHeight, viewHeight, -1.0f, 1.0f);

        model = glm::translate(model, glm::vec3(pos.x, pos.y, 0.0f));
        model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, glm::vec3(scale.x, scale.y, 1.0f));
    }

    void Draw(const std::vector<GLuint>& indices) {
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
    }

    void setupBox2D(b2BodyId bodyId, glm::vec2 fullScale, const std::vector<GLuint>& indices) {
        glm::vec3 bodyPA = physics::getPosAndAngle(bodyId);
        setupMatrices(glm::vec2(bodyPA.x, bodyPA.y), fullScale, bodyPA.z);
        Draw(indices);
    }

    Window(int width, int height, const std::string& name) {
        #ifdef _WIN32
            if (!glfwInit()) {
                std::cout << "Failed To Start GLFW" << std::endl;
                return;
            }
        #elif defined(__linux__)
            glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
            if (!glfwInit()) {
                std::cout << "Failed To Start GLFW" << std::endl;
                return;
            }
        #elif defined(__APPLE__)
            if (!glfwInit()) {
                std::cout << "Failed To Start GLFW" << std::endl;
                return;
            }
        #endif

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        window = glfwCreateWindow(width, height, name.c_str(), NULL, NULL);
        if (!window) {
            glfwTerminate();
            std::cout << "Failed To Create Window" << std::endl;
            return;
        }
        glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
        glfwMakeContextCurrent(window);

        glewExperimental = GL_TRUE;
        if (glewInit() != GLEW_OK) {
            glfwDestroyWindow(window);
            glfwTerminate();
            std::cout << "Failed To Start GLEW" << std::endl;
            return;
        }
        glViewport(0, 0, bufferWidth, bufferHeight);

            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
            ImGui_ImplGlfw_InitForOpenGL(window, true);
            ImGui_ImplOpenGL3_Init("#version 330");

            double uiScale = 2.0;
            ImGuiStyle& style = ImGui::GetStyle();
            ImGuiIO& io = ImGui::GetIO();
            style.ScaleAllSizes(uiScale);
            style.FontScaleMain = uiScale;

            io.Fonts->AddFontFromFileTTF("../Fonts/Roboto-Medium.ttf", 16.0f);
    }

    void cleanUp() {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        b2DestroyWorld(physics::worldId);
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        glDeleteProgram(shaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
    }
};

namespace entities {
    inline const std::string staticBox = "staticBox";
    inline const std::string dynamicBox = "dynamicBox";
    inline const std::string staticCircle = "staticCircle";
    inline const std::string dynamicCircle = "dynamicCircle";

    struct Entity {
        float entityHealth = 100.0f;
        float entitySpeed = 25.0f;
        float entityAcceleration = 1.0f;
        std::string entityName = "entity";
        int entityTag = 0;
        int entitySecondaryTag = 0;
        glm::vec2 entityScale = {1.0f, 1.0f};
        glm::vec2 entityPos = {0.0f, 0.0f};
        glm::vec3 entityColor = {1.0f, 1.0f, 1.0f};
        float entityAngle = 0.0f;
        float entityBounce = 0.0f;
        float entityDensity = 1.0f;
        float entityFriction = 0.3f;
        bool hasCollided = false;
        b2BodyId entityId = b2_nullBodyId;
        GLuint entityColorLoc = presets::colorLoc;

        Entity(glm::vec2 pos = {0.0f, 0.0f}, glm::vec2 scale = {1.0f, 1.0f}) {
            entityPos = pos;
            entityScale = scale;
        }
    };

    inline bool checkTag(int tag, Entity entity) {
        bool isTag = false;
        if (entity.entityTag == tag) {
            isTag = true;
        }
        return isTag;
    }

    inline void initEntity(Entity& entity, const std::string& type) {
        if (type == staticBox) {
            entity.entityId = physics::createStaticBox(entity.entityPos, glm::vec2(entity.entityScale.x / 2, entity.entityScale.y / 2), entity.entityAngle, entity.entityBounce, entity.entityFriction);
        } else if (type == dynamicBox) {
            entity.entityId = physics::createDynamicBox(entity.entityPos, glm::vec2(entity.entityScale.x / 2, entity.entityScale.y / 2), entity.entityAngle, entity.entityBounce, entity.entityDensity, entity.entityFriction);
        } else if (type == staticCircle) {
            entity.entityId = physics::createStaticCircle(entity.entityPos, entity.entityScale.x / 2, entity.entityBounce, entity.entityFriction);
        } else if (type == dynamicCircle) {
            entity.entityId = physics::createDynamicCircle(entity.entityPos, entity.entityScale.x / 2, entity.entityBounce, entity.entityDensity, entity.entityFriction);
        }
    }

    inline void drawEntity(const Entity& entity, Window window, const std::vector<GLuint>& indices) {
        glm::vec3 bodyPA = physics::getPosAndAngle(entity.entityId);
        glUniform3f(entity.entityColorLoc, entity.entityColor.x, entity.entityColor.y, entity.entityColor.z);
        window.setupMatrices(glm::vec2(bodyPA.x, bodyPA.y), entity.entityScale, bodyPA.z);
        window.Draw(indices);
    }

    inline void detectCollision(Entity& collider, Entity& collided) {
        if (B2_ID_EQUALS(collider.entityId, collided.entityId)) return;

        glm::vec2 colliderPos = glm::vec2(physics::getPosAndAngle(collider.entityId).x, physics::getPosAndAngle(collider.entityId).y);
        glm::vec2 collidedPos = glm::vec2(physics::getPosAndAngle(collided.entityId).x, physics::getPosAndAngle(collided.entityId).y);

        float halfWidth  = (collider.entityScale.x / 2.0f) + (collided.entityScale.x / 2.0f);
        float halfHeight = (collider.entityScale.y / 2.0f) + (collided.entityScale.y / 2.0f);

        if (colliderPos.x <= collidedPos.x + halfWidth && 
            colliderPos.x >= collidedPos.x - halfWidth &&
            colliderPos.y <= collidedPos.y + halfHeight &&
            colliderPos.y >= collidedPos.y - halfHeight) {
            collider.hasCollided = true;
            collided.hasCollided = true;
        } else {
            collider.hasCollided = false;
            collided.hasCollided = false;
        }
    }

    inline bool checkHealth(Entity entity) {
        bool isZero = false;
        if (entity.entityHealth <= 0.0f) {
            isZero = true;
        }
        return isZero;
    }

    inline void destroyEntity(Entity& entity) {
        if (B2_IS_NON_NULL(entity.entityId)) {
            b2DestroyBody(entity.entityId);
            entity.entityId = b2_nullBodyId;
        }
    }

    inline void Debugger(const entities::Entity& entity) {
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));

        ImGui::Begin("Entity Stats", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize);
        ImGui::Separator();
        ImGui::Text("Entity Properties");
        ImGui::Separator();
        ImGui::Text("Health : %.1f", entity.entityHealth);
        ImGui::Text("X Velocity : %.1f", b2Body_GetLinearVelocity(entity.entityId).x);
        ImGui::SameLine();
        ImGui::Text("Y Velocity : %.1f", b2Body_GetLinearVelocity(entity.entityId).y);
        ImGui::Text("Angle : %.1f", entity.entityAngle);
        ImGui::Text("Bounce : %.1f", entity.entityBounce);

        ImGui::Separator();
        ImGui::Text("Entity Identifiers");
        ImGui::Separator();
        ImGui::Text("Entity Name : %s", entity.entityName.c_str());
        ImGui::Text("X Scale : %.1f", entity.entityScale.x);
        ImGui::SameLine();
        ImGui::Text("Y Scale : %.1f", entity.entityScale.y);
        ImGui::Separator();
        ImGui::Text("X Position : %.1f", b2Body_GetPosition(entity.entityId).x);
        ImGui::SameLine();
        ImGui::Text("Y Position : %.1f", b2Body_GetPosition(entity.entityId).y);
        ImGui::End();
    }
}

struct Timer {
    double waitTime;
    bool isOneShot;
    bool isRunning = false;

    Timer(double wTime, bool oneShot = false) {
        waitTime = wTime;
        isOneShot = oneShot;
    }

    void start() {
        isRunning = true;
        lastTime = glfwGetTime();
    }

    void stop() {
        isRunning = false;
    }

    bool update() {
        currentTime = glfwGetTime();
        if (isRunning) {
            if (isOneShot) {
                if (currentTime - lastTime >= waitTime) {
                    stop();
                    lastTime = currentTime;
                    return true;
                } else {
                    return false;
                }
            } else {
                if (currentTime - lastTime >= waitTime) {
                    lastTime = currentTime;
                    return true;
                } else {
                    return false;
                }
            }
        } else {
            return false;
        }
    }

    private:
        double lastTime;
        double currentTime;
};
