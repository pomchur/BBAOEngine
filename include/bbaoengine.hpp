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
#include <box2d/box2d.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Console And Math Related Functions
namespace console {
    // =====PRINT=====
    // Prints The Output Onto The Terminal
    inline void print(auto output, const bool endLine = true) {
        if (endLine) {
            std::cout << output << std::endl;
        } else {
            std::cout << output;
        }
    }
    // EXAMPLE
    /*
     * console::print("Hello World");
     * console::print("Hello World", false);
     */
    // EXAMPLE
    // =====PRINT=====

    // =====RANDONUMBERS=====
    // Sets Up A Random Integer Generator Given Minimum And Maximum Value. Gen Must Still Be Used.
    inline std::uniform_int_distribution<> randomInt(int min, int max) {
        std::uniform_int_distribution<> random(min, max);
        return random;
    }
    // EXAMPLE
    /*
     * std::random_device rd;
     * std::mt19937 gen(rd());
     * auto randInt = console::randomInt(0, 100);
     * int number = randInt(gen);
     */
    // EXAMPLE

    // Sets Up A Random Float Generator Given Minimum And Maximum Value. Gen Must Still Be Used.
    inline std::uniform_real_distribution<float> randomFloat(float min, float max) {
        std::uniform_real_distribution<float> random(min, max);
        return random;
    }
    // EXAMPLE
    /*
     * std::random_device rd;
     * std::mt19937 gen(rd());
     * auto randFloat = console::randomFloat(0.0f, 100.0f);
     * float floatNumber = randomFloat(gen);
     */
    // EXAMPLE
    // =====RANDOMNUMBERS=====

    // =====LERP=====
    // Takes a To b In Increments Of t.
    inline float lerp(float a, float b, float t) {
        return a + t * (b - a);
    }
    // EXAMPLE
    /*
     * console::lerp(0.0f, 10.0f, 1.0f); // 0.0f Moves To 10.0f In Increments Of 1.0f.
     */
    // EXAMPLE
    // =====LERP=====
}

// Physics Related Functions ( Uses Box2D And GLM )
namespace physics {
    // =====WORLD=====
    // World Gravity
    inline glm::vec2 gravity = glm::vec2(0.0f, -25.0f);

    // World Creation ( Already Used Within The Namespace. Re-usage Isn't Needed ).
    // Call This Before The Main Loop.
    inline b2WorldId createWorldId(glm::vec2 worldGravity) {
        b2WorldDef world = b2DefaultWorldDef();
        world.gravity = {worldGravity.x, worldGravity.y};
        b2WorldId worldId = b2CreateWorld(&world);

        return worldId;
    }

    inline b2WorldId worldId = createWorldId(gravity);
    // =====WORLD=====

    // =====STATIC SHAPES=====
    // Creates Static Shapes And Returns BodyIds So They Can Be Used And Edited.
    // Call These Before The Main Loop.
    inline b2BodyId createStaticBox(glm::vec2 pos, glm::vec2 halfScale, bool enableContactEvents = true, float angle = 0.0f, float bounce = 0.0f, float friction = 0.3f) {
        b2BodyDef body = b2DefaultBodyDef();
        body.position = {pos.x, pos.y};
        body.rotation = b2MakeRot(glm::radians(angle));
        b2BodyId bodyId = b2CreateBody(worldId, &body);

        b2Polygon bodyBox = b2MakeBox(halfScale.x, halfScale.y);
        b2ShapeDef bodyShape = b2DefaultShapeDef();
        bodyShape.material.friction = friction;
        bodyShape.material.restitution = bounce;
        bodyShape.enableContactEvents = enableContactEvents;
        b2CreatePolygonShape(bodyId, &bodyShape, &bodyBox);

        return bodyId;
    }

    inline b2BodyId createStaticCircle(glm::vec2 pos, float radius, bool enableContactEvents = true, float bounce = 0.0f, float friction = 0.3f) {
        b2BodyDef body = b2DefaultBodyDef();
        body.position = {pos.x, pos.y};
        b2BodyId bodyId = b2CreateBody(worldId, &body);

        b2Circle bodyCircle;
        bodyCircle.center = {0.0f, 0.0f};
        bodyCircle.radius = radius;

        b2ShapeDef bodyShape = b2DefaultShapeDef();
        bodyShape.material.friction = friction;
        bodyShape.material.restitution = bounce;
        bodyShape.enableContactEvents = enableContactEvents;
        b2CreateCircleShape(bodyId, &bodyShape, &bodyCircle);

        return bodyId;
    }
    // =====STATIC SHAPES=====

    // =====DYNAMIC SHAPES=====
    // Creates Dynamic Shapes And Returns BodyIds So They Can Be Used And Edited.
    // Call These Before The Main Loop.
    inline b2BodyId createDynamicBox(glm::vec2 pos, glm::vec2 halfScale, bool enableContactEvents = true, float angle = 0.0f, float bounce = 0.0f, float density = 1.0f, float friction = 0.3f) {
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
        bodyShape.enableContactEvents = enableContactEvents;
        b2CreatePolygonShape(bodyId, &bodyShape, &bodyBox);

        return bodyId;
    }

    inline b2BodyId createDynamicCircle(glm::vec2 pos, float radius, bool enableContactEvents = true, float bounce = 0.0f, float density = 1.0f, float friction = 0.3f) {
        b2BodyDef body = b2DefaultBodyDef();
        body.position = {pos.x, pos.y};
        body.type = b2_dynamicBody;
        b2BodyId bodyId = b2CreateBody(worldId, &body);

        b2Circle bodyCircle;
        bodyCircle.center = {0.0f, 0.0f};
        bodyCircle.radius = radius;

        b2ShapeDef bodyShape = b2DefaultShapeDef();
        bodyShape.density = density;
        bodyShape.material.friction = friction;
        bodyShape.material.restitution = bounce;
        bodyShape.enableContactEvents = enableContactEvents;
        b2CreateCircleShape(bodyId, &bodyShape, &bodyCircle);

        return bodyId;
    }
    // =====DYNAMIC SHAPES=====

    // =====GETPOSANDANGLE=====
    // Returns A Vector 3 Containing The X Position, Y Position And Angle Of A Body.
    // Call This Inside The Main Loop For Constantly Updated Values.
    // X = X Position
    // Y = Y Position
    // Z = Angle
    inline glm::vec3 getPosAndAngle(b2BodyId body) {
        b2Vec2 bodyPos = b2Body_GetPosition(body);
        float bodyAngle = b2Rot_GetAngle(b2Body_GetRotation(body));

        return {bodyPos.x, bodyPos.y, bodyAngle};
    }
    // =====GETPOSANDANGLE====

    // =====GETVELOCITY=====
    // Returns A Vector 2 Containing The X Velocity And Y Velocity Of A Body.
    // Call This Anywhere ( Usually Inside The Main Loop For Constantly Updated Values ).
    inline glm::vec2 getVelocity(b2BodyId bodyId) {
        glm::vec2 velocity = glm::vec2(b2Body_GetLinearVelocity(bodyId).x, b2Body_GetLinearVelocity(bodyId).y);
        return velocity;
    }
    // =====GETVELOCITY=====

    // =====DETECTCOLLISION=====
    // Returns A Bool Determining Whether An Object Has Collided With Another ( If Working With Entities, Detect Collisions Using The Function In The Entities Namespace ).
    // Call This Inside The Main Loop For Constantly Updated Values.
    inline bool detectCollision(b2BodyId collider, b2BodyId collided, glm::vec2 fullColliderSize, glm::vec2 fullCollidedSize) {
        if (B2_ID_EQUALS(collider, collided)) return false;

        glm::vec2 colliderPos = physics::getPosAndAngle(collider);
        glm::vec2 collidedPos = physics::getPosAndAngle(collided);

        float halfWidth  = (fullColliderSize.x / 2.0f) + (fullCollidedSize.x / 2.0f);
        float halfHeight = (fullColliderSize.y / 2.0f) + (fullCollidedSize.y / 2.0f);

        if (colliderPos.x <= collidedPos.x + halfWidth && 
            colliderPos.x >= collidedPos.x - halfWidth &&
            colliderPos.y <= collidedPos.y + halfHeight &&
            colliderPos.y >= collidedPos.y - halfHeight) {
            return true;
        }
        return false;
    }
    // =====DETECTCOLLISION=====

    // =====WORLDBOX=====
    // Creates Roof, Left And Right Borders ( Use This For An Enclosed Space ).
    // Call This Before The Main Loop.
    inline void worldBox(glm::vec2 halfXScale, glm::vec2 halfYScale) {
        b2BodyId roof = physics::createStaticBox(glm::vec2(0.0f, 50.0f), halfXScale);
        b2BodyId left = physics::createStaticBox(glm::vec2(-50.0f, 0.0f), halfYScale);
        b2BodyId right = physics::createStaticBox(glm::vec2(50.0f, 0.0f), halfYScale);
    }
    // =====WORLDBOX=====
}

// Preset Variables And Configurations For Quick Simulations And Or Less Lines Of Code ( These Are Not Necessary To Use In Every Program ).
namespace presets {

    // =====SHADERSOURCES=====
    // The Vertex Shader Source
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

    // The Fragment Shader Source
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
    // =====SHADERSOURCES=====

    // The Locations Of Uniform Variables Within The Vertex Shader Source ( THESE ARE NOT INITIALIZED, USE uniformVariableLoc = glGetUniformLocation(shaderProgram, "uniformVariable"); )
    inline GLuint colorLoc;
    inline GLuint isCircleLoc;

    // Vertices For Box Shapes, isCircleLoc, If True, Turns The Box Shapes Into Circles.
    inline const std::vector<GLfloat> vertices = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        -0.5f, 0.5f, 0.0f,
        0.5f, 0.5f, 0.0f,
    };

    // Indices Of The Vertices. Use This Array When Drawing Graphics On The Screen If You Don't Know How Low Level Graphics Work.
    inline const std::vector<GLuint> indices = {
        0, 1, 2,
        1, 3, 2,
    };

    // Time Step Locks The Program's FPS.
    constexpr float timeStep = 1.0f / 60.0f; // 1.0f / 60.0f = 60 FPS.

    // Sub Step Count Does Something, I Don't Know, It Is Still Needed When Calling b2World_Step or CallPreliminaries.
    constexpr int subStepCount = 4;

}

// Where All Of The Graphics Are Drawn.
struct Window {

    // Default Initialized Variables ( These Are Used By The Library, You Don't Need To Use Them ).
    GLFWwindow* window = nullptr;
    GLuint VAO = 0, VBO = 0, EBO = 0, shaderProgram = 0;
    int bufferWidth = 0, bufferHeight = 0;
    glm::vec3 bgColor = glm::vec3(0.0f, 0.0f, 0.0f); // Use This To Change The Background Color.

    glm::mat4 model, projection;
    GLuint modelLoc, projectionLoc;

    // Used For Instant Like Movement. Instantly Moving From Point A To B.
    // Call This Inside Of The Main Loop.
    void getInputStyle_Instant(b2BodyId bodyId, float speed, glm::bvec4 allowedMovements = glm::bvec4(true, true, true, true)) const {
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

    // Used For Brake Like Movement. Gradually Moving From Point A To B ( It Also Has Deceleration ).
    // Call This Inside Of The Main Loop.
    void getInputStyle_Brake(b2BodyId bodyId, float acceleration, glm::bvec4 allowedMovements = glm::bvec4(true, true, true, true)) const {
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

    // Used For Instant Movement For Static Bodies.
    // Use This Inside Of The Main Loop.
    void getStaticInput(const b2BodyId& bodyId, const glm::vec2 halfSize, const float speed, const glm::bvec4 allowedMovements) const {
        const glm::vec3 staticPA = physics::getPosAndAngle(bodyId);
        glm::vec2 pos = {staticPA.x, staticPA.y};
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

    // DO NOT USE THIS FOR NOW
    // Sets Borders For An Object ( Use This If You Are Not Using Box2D Or Entities ).
    static void setObjectBorders(const b2BodyId& bodyId, const glm::vec2 halfSize, const glm::vec2 threshold) {
        glm::vec2 pos = {physics::getPosAndAngle(bodyId).x, physics::getPosAndAngle(bodyId).y};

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
    // DO NOT USE THIS FOR NOW

    // IMPORTANT : Sets Up The Shaders So Graphics Can Be Drawn To The Screen.
    // Use This Before The Main Loop.
    void setupShaders(const char* vSource, const char* fSource, const std::vector<GLfloat>& vertices, const std::vector<GLuint>& indices) {
        // Creates A Vertex Shader, Takes A Shader Source's Information And Compiles It.
        const GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vShader, 1, &vSource, nullptr);
        glCompileShader(vShader);

        const GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fShader, 1, &fSource, nullptr);
        glCompileShader(fShader);

        // Creates A Shader Program, Attaches Compiled Shaders And Links Everything Together To Send To The GPU.
        shaderProgram = glCreateProgram();
        glAttachShader(shaderProgram, vShader);
        glAttachShader(shaderProgram, fShader);
        glLinkProgram(shaderProgram);

        // Receives The Uniform Locations For The Model And Projection Locations.
        modelLoc = glGetUniformLocation(shaderProgram, "model");
        projectionLoc = glGetUniformLocation(shaderProgram, "projection");

        // Deletes Shaders Since They Are Already Attached To The Program.
        glDeleteShader(vShader);
        glDeleteShader(fShader);

        // I Do Not Fully Understand The Graphics Pipeline So I Cannot Explain This Portion Or I Cannot Explain It Simply Because I Cannot Put It Into Words. It Will Be Updated When I Fully Understand The Pipeline.
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

        glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(indices.size() * sizeof(GLuint)), indices.data(), GL_STATIC_DRAW);

        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(GLfloat)), vertices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, nullptr);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }

    // Calls All Important Functions For The Main Loop.
    // Use This At The Start Of The Main Loop
    void callPreliminaries(const float timeStep, const int subStepCount) {
        glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
        glViewport(0, 0, bufferWidth, bufferHeight);
        glfwPollEvents();
        glClearColor(bgColor.x, bgColor.y, bgColor.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        b2World_Step(physics::worldId, timeStep, subStepCount);
    }

    // I Do Not Fully Understand The Graphics Pipeline So I Cannot Explain This Portion Or I Cannot Explain It Simply Because I Cannot Put It Into Words. It Will Be Updated When I Fully Understand The Pipeline.
    // Call This Inside Of The Main Loop.
    void setupMatrices(const glm::vec2 pos, const glm::vec2 scale, const float angle) {
        const float aspectRatio = static_cast<float>(bufferWidth) / static_cast<float>(bufferHeight);
        constexpr float viewHeight = 50.0f;
        const float viewWidth = viewHeight * aspectRatio;

        model = glm::mat4(1.0f);
        projection = glm::ortho(-viewWidth, viewWidth, -viewHeight, viewHeight, -1.0f, 1.0f);

        model = glm::translate(model, glm::vec3(pos.x, pos.y, 0.0f));
        model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, glm::vec3(scale.x, scale.y, 1.0f));
    }

    // Pair These Two Together To Draw Graphics On The Screen If You Are Not Using Box2D.

    // I Do Not Fully Understand The Graphics Pipeline So I Cannot Explain This Portion Or I Cannot Explain It Simply Because I Cannot Put It Into Words. It Will Be Updated When I Fully Understand The Pipeline.
    // Call This Inside Of The Main Loop.
    void Draw(const std::vector<GLuint>& indices) {
        glUniformMatrix4fv(static_cast<GLint>(modelLoc), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(static_cast<GLint>(projectionLoc), 1, GL_FALSE, glm::value_ptr(projection));
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr);
    }

    // Draws A Box2D Object Onto The Screen.
    // Call This At The Start Of The Main Loop.
    // Call This When Working With Box2D.
    void setupBox2D(const b2BodyId& bodyId, const glm::vec2 fullScale, const std::vector<GLuint>& indices) {
        const glm::vec3 bodyPA = physics::getPosAndAngle(bodyId);
        setupMatrices(glm::vec2(bodyPA.x, bodyPA.y), fullScale, bodyPA.z);
        Draw(indices);
    }

    // Window Initialization
    Window(const int width, const int height, const std::string& name) {
        // Checks The Operating System So It Uses The Correct GLFW Initialization.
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

        // I'm Not Really Sure What These Do. When I Fully Understand The Graphics Pipeline As Well As How These Things Work. They Will Be Updated.
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

        // Creates The Actual Window
        window = glfwCreateWindow(width, height, name.c_str(), nullptr, nullptr);
        if (!window) {
            glfwTerminate();
            std::cout << "Failed To Create Window" << std::endl;
            return;
        }

        // When I Fully Understand The Graphics Pipeline As well As How These Things Work. They Will Be Updated.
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
    }

    // Destroys Items When The Window Shuts Down.
    void cleanUp() const {
        b2DestroyWorld(physics::worldId);
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        glDeleteProgram(shaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
    }
};

// Entity Creation And Usage
namespace entities {

    // Entity Types And Shapes
    inline constexpr std::string_view staticBox = "staticBox";
    inline constexpr std::string_view dynamicBox = "dynamicBox";
    inline constexpr std::string_view staticCircle = "staticCircle";
    inline constexpr std::string_view dynamicCircle = "dynamicCircle";

    struct Entity {
        // Create Entities Before The Main Loop Unless Certain Conditions Require You To Create Them Inside The Main Loop.
        // Basic Entity Properties
        std::string_view entityName = "entity";
        float entityHealth = 100.0f;
        float entitySpeed = 25.0f;
        float entityAcceleration = 1.0f;
        float entityAngle = 0.0f;
        glm::vec2 entityScale = {1.0f, 1.0f};
        glm::vec2 entityPos = {0.0f, 0.0f};
        glm::vec3 entityColor = {1.0f, 1.0f, 1.0f};

        // Advanced Entity Properties
        float entityBounce = 0.0f;
        float entityDensity = 1.0f;
        float entityFriction = 0.3f;
        b2BodyId entityId = b2_nullBodyId;
        GLuint entityColorLoc = presets::colorLoc;

        // Entity Tags ( It Is Recommended That Enums Are Used For Entity Tags ).
        int entityPrimaryTag = 0;
        int entitySecondaryTag = 0;

        // Entity Check Results
        bool hasCollided = false;
        bool isOnGround = false; // Use It If Needed ( Not Necessary ).

        // Entity Creation
        explicit Entity(int primaryTag = 0, const glm::vec2 pos = {0.0f, 0.0f}, const glm::vec2 scale = {1.0f, 1.0f}, int secondaryTag = 0) {
            entityPos = pos;
            entityScale = scale;
            entityPrimaryTag = primaryTag;
            entitySecondaryTag = secondaryTag;
        }
    };

    // Checks The Primary Tag Of An Entity.
    // Call This Anywhere.
    inline bool checkPrimaryTag(const int primaryTag, const Entity& entity) {
        if (entity.entityPrimaryTag == primaryTag) {
            return true;
        }
        return false;
    }

    // Checks The Primary Tag Of An Entity.
    // Call This Anywhere.
    inline bool checkSecondaryTag(const int secondaryTag, const Entity& entity) {
        if (entity.entitySecondaryTag == secondaryTag) {
            return true;
        }
        return false;
    }

    // Checks Both Tags Of An Entity.
    // Call This Anywhere.
    inline bool checkAllTags(const int tag, const Entity& entity) {
        if (entity.entityPrimaryTag == tag || entity.entitySecondaryTag == tag) {
            return true;
        }
        return false;
    }

    // Checks If An Entity Is On The Ground.
    // Call This Inside The Main Loop For Constant Checks.
    inline bool checkIsOnGround(const Entity& object, const Entity& groundObject, const int groundTag) {
        const glm::vec2 objectPos = physics::getPosAndAngle(object.entityId);
        const glm::vec2 groundObjectPos = physics::getPosAndAngle(groundObject.entityId);
        if ((groundObject.entityPrimaryTag == groundTag || groundObject.entitySecondaryTag == groundTag) &&
            objectPos.y <= groundObjectPos.y + (groundObject.entityScale.y / 2) + (object.entityScale.y / 2) && objectPos.y >= groundObjectPos.y &&
            objectPos.x <= groundObjectPos.x + (groundObject.entityScale.x / 2) + (object.entityScale.x / 2) &&
            objectPos.x >= groundObjectPos.x - (groundObject.entityScale.x / 2) - (object.entityScale.x / 2)) {
            return true;
        }
        return false;
    }

    // Sets The Entity's Null BodyId To A Non-Null BodyId.
    // Call This Before The Main Loop.
    inline void initEntity(Entity& entity, const std::string_view type) {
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

    // Draws The Entity Onto The Screen.
    // Call This Inside The Main Loop.
    inline void drawEntity(const Entity& entity, Window& window, const std::vector<GLuint>& indices) {
        const glm::vec3 bodyPA = physics::getPosAndAngle(entity.entityId);
        glUniform3f(static_cast<GLint>(entity.entityColorLoc), entity.entityColor.x, entity.entityColor.y, entity.entityColor.z);
        window.setupMatrices(glm::vec2(bodyPA.x, bodyPA.y), entity.entityScale, bodyPA.z);
        window.Draw(indices);
    }

    // Detects Entity Collision.
    // Call This Inside The Main Loop For Constant Checks.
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

    // Checks Entity Health.
    // Call This Inside The Main Loop For Constant Checks.
    inline bool checkHealth(const Entity& entity) {
        bool isZero = false;
        if (entity.entityHealth <= 0.0f) {
            isZero = true;
        }
        return isZero;
    }

    // Destroys An Entity.
    inline void destroyEntity(Entity& entity) {
        if (B2_IS_NON_NULL(entity.entityId)) {
            b2DestroyBody(entity.entityId);
            entity.entityId = b2_nullBodyId;
        }
    }
}

// Timer Creation
struct Timer {
    // Timer Properties
    double waitTime;
    bool isOneShot;
    bool isRunning = false;

    // Timer Initialization
    explicit Timer(const double wTime, const bool oneShot = false) {
        waitTime = wTime;
        isOneShot = oneShot;
    }

    // Starts The Timer.
    // Call This Before The Main Loop.
    void start() {
        isRunning = true;
        lastTime = glfwGetTime();
    }

    // Stops The Timer.
    void stop() {
        isRunning = false;
    }

    // Updates The Timer And Returns A Bool.
    // Call This In The Main Loop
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
        // These Are Automatically Set Using glfwGetTime().
        double lastTime = 0.0; // The Time When The Program First Started Or How Long It Took To Start.
        double currentTime = 0.0; // Updates While The Program Is Running
};
