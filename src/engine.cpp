#include "../include/bbaoengine.hpp"

int width = 800, height = 800;
std::string name = "Engine";

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> randxBounce(25.0f, 50.0f);
std::uniform_int_distribution<> posiOrnega(1, 2);

const char* vSource = R"(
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

const char* fSource = R"(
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

std::vector<GLfloat> vertices = {
    -0.5f, -0.5f, 0.0f,
    0.5f, -0.5f, 0.0f,
    -0.5f, 0.5f, 0.0f,
    0.5f, 0.5f, 0.0f,
};

std::vector<GLuint> indices = {
    0, 1, 2,
    1, 3, 2,
};

// Border Properties
glm::vec2 wallSize = glm::vec2(0.5f, 50.0f);
glm::vec2 groundSize = glm::vec2(50.0f, 0.5f);
b2BodyId ground = graphics::createStaticBox(glm::vec2(0.0f, -50.0f), glm::vec2(50.0f, 0.05f), 0.0f);
b2BodyId roof = graphics::createStaticBox(glm::vec2(0.0f, 50.0f), glm::vec2(50.0f, 0.05f), 0.0f);
b2BodyId rightPaddle = graphics::createStaticBox(glm::vec2(50.0f - 5.0f, 0.0f), glm::vec2(2.5f, 25.0f), 0.0f);

// Player Properties
b2BodyId player = graphics::createStaticBox(glm::vec2(-50.0f + 5.0f, 0.0f), glm::vec2(2.5f, 25.0f), 0.0f);
float speed = 10.0f;
float jumpPower = 25.0f;
float isOnGround = false;

// Other Properties
b2BodyId ball = graphics::createDynamicCircle(glm::vec2(0.0f, 0.0f), 5.0f, 1.0f);

glm::vec3 bgColor = glm::vec3(0.0f, 0.0f, 0.0f);

// Player Checks
void checkIsOnGround(glm::vec2 bodyPos, glm::vec2 range, glm::vec2 secondaryRange = glm::vec2(0.0f, 0.0f)) {
    if (bodyPos.y <= range.x && bodyPos.y >= range.y || bodyPos.y <= secondaryRange.x && bodyPos.y >= secondaryRange.y) {
        isOnGround = true;
    } else {
        isOnGround = false;
    }
}
void getLastYPos(glm::vec2 pos, glm::vec2 velocity, glm::vec2& container) {
    if (velocity.y <= 0.0f && velocity.y >= -0.1f || velocity.y <= -0.0f && velocity.y >= -0.1f) {
        container.x = pos.y;
    }

    if (std::fabs(pos.y - container.x) > 1.0f) {
        container.y = container.x;
    }
}

// Shader Locations
GLuint isCircleLoc;
GLuint colorLoc;

// ImGui Functions
void Debugger(float speed, float jumpPower, glm::vec2 pos, float angle, glm::vec2 velocity) {
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));

    ImGui::Begin("Debugger", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    ImGui::Text("Player Properties");
    ImGui::Separator();

    // Movement
    ImGui::Text("Speed : %.1f", speed);
    ImGui::Text("Jump Power : %.1f", jumpPower);
    ImGui::Separator();
    ImGui::Text("Velocity");
    ImGui::Separator();
    ImGui::Text("X : %.1f", velocity.x);
    ImGui::Text("Y : %.1f", velocity.y);

    // Position And Angle
    ImGui::Separator();
    ImGui::Text("Position");
    ImGui::Separator();
    ImGui::Text("X Position : %.1f", pos.x);
    ImGui::Text("Y Position : %.1f", pos.y);
    ImGui::Text("Angle : %.1f", angle);
    ImGui::End();
}

int main() {
    // Window Initialization
    graphics::Window engine(width, height, name);
    float timeStep = 1.0f / 60.0f;
    int subStepCount = 4;
    b2Body_SetLinearVelocity(ball, {50.0f, 0.0f});
    glm::vec2 ballVelocity = glm::vec2(50.0f, 50.0f);

    // Preliminary Functions
    engine.setupShaders(vSource, fSource, vertices, indices);
    isCircleLoc = glGetUniformLocation(engine.shaderProgram, "isCircle");
    colorLoc = glGetUniformLocation(engine.shaderProgram, "color");
    while (!glfwWindowShouldClose(engine.window)) {
        glfwPollEvents();
        glfwGetFramebufferSize(engine.window, &engine.bufferWidth, &engine.bufferHeight);
        glViewport(0, 0, engine.bufferWidth, engine.bufferHeight);
        glClearColor(bgColor.x, bgColor.y, bgColor.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(engine.shaderProgram);
        b2World_Step(graphics::worldId, timeStep, subStepCount);
        engine.getStaticInput(player, glm::vec2(2.5f, 25.0f), 5.0f, glm::bvec4(true, false, true, false));
        engine.setObjectBorders(rightPaddle, glm::vec2(2.5f, 25.0f), glm::vec2(50.0f, 50.0f));

        bool hasBallCollidedPlayer = graphics::detectCollision(ball, player, glm::vec2(10.0f, 10.0f));
        bool hasBallCollidedRightPaddle = graphics::detectCollision(ball, rightPaddle, glm::vec2(10.0f, 10.0f));

        if (hasBallCollidedPlayer) {
            if (posiOrnega(gen) == 1) {
                ballVelocity.y = std::abs(ballVelocity.y) + 10.0f;
                ballVelocity.y *= 1.0f;
            } else {
                ballVelocity.y = std::abs(ballVelocity.y) + 10.0f;
                ballVelocity.y *= -1.0f;
            }
            ballVelocity.x += 10.0f;
            b2Body_SetLinearVelocity(ball, {ballVelocity.x, ballVelocity.y});
        }

        if (hasBallCollidedRightPaddle) {
            if (posiOrnega(gen) == 1) {
                ballVelocity.y = std::abs(ballVelocity.y) + 10.0f;
                ballVelocity.y *= 1.0f;
            } else {
                ballVelocity.y = std::abs(ballVelocity.y) + 10.0f;
                ballVelocity.y *= -1.0f;
            }
            ballVelocity.x += 10.0f;
            b2Body_SetLinearVelocity(ball, {-ballVelocity.x, ballVelocity.y});
        } 

        graphics::print(ballVelocity.x);
        graphics::print(ballVelocity.y);

        // Static Objects
        glUniform1i(isCircleLoc, 0);
        glUniform3f(colorLoc, 1.0f, 1.0f, 1.0f);
        engine.setupBox2D(player, glm::vec2(5.0f, 50.0f), indices);
        engine.setupBox2D(rightPaddle, glm::vec2(5.0f, 50.0f), indices);
        glm::vec2 rightPaddlePos = glm::vec2(graphics::getPosAndAngle(rightPaddle).x, graphics::getPosAndAngle(rightPaddle).y);
        glm::vec2 ballPos = glm::vec2(graphics::getPosAndAngle(ball).x, graphics::getPosAndAngle(ball).y);
        b2Rot rightPaddleRot = b2MakeRot(graphics::getPosAndAngle(rightPaddle).z);
        b2Body_SetTransform(rightPaddle, {50.0f - 5.0f, ballPos.y}, rightPaddleRot);


        // Dynamic Objects
        glUniform1i(isCircleLoc, 1);
        engine.setupBox2D(ball, glm::vec2(10.0f, 10.0f), indices);

        // ImGui
        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        // Debugger(speed, jumpPower, playerPos, playerPA.z, glm::vec2(velocity.x, velocity.y));

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(engine.window);
    }

    engine.cleanUp();
}