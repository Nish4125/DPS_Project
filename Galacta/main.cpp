// Galacta — Final Project (Space Invaders)
// OpenGL 3.3 Core | C++17 | GLSL 330
// =====================================================

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <string>

#include "shaders.h"

// =====================================================
// Constants
// =====================================================
const unsigned int SCREEN_WIDTH  = 1800;
const unsigned int SCREEN_HEIGHT = 1200;

// =====================================================
// Custom Types and State
// =====================================================
int score = 0;
int lives = 3;
bool isGameOver = false;

// Player settings
float playerX = SCREEN_WIDTH / 2.0f;
float playerY = 60.0f;
const float PLAYER_WIDTH  = 70.0f;  // slightly wider to accommodate new ship design
const float PLAYER_HEIGHT = 40.0f;
const float PLAYER_SPEED  = 600.0f;

// Bullet settings
const float BULLET_SPEED    = 800.0f;
const float BULLET_WIDTH    = 6.0f;
const float BULLET_HEIGHT   = 15.0f;
const float BULLET_COOLDOWN = 0.5f;

struct Bullet {
    float x, y, dy;
    bool active;
};
std::vector<Bullet> bullets;
double lastShotTime = 0.0;

// Obstacle Block
struct ObstacleBlock {
    float x, y, w, h;
    bool active;
    glm::vec3 color;
};
std::vector<ObstacleBlock> obstacles;

// Alien
struct Alien {
    float x, y, w, h;
    bool active;
    glm::vec3 color;
};
std::vector<Alien> aliens;
float alienDirectionX = 1.0f;
const float BASE_ALIEN_SPEED = 50.0f;
const float ALIEN_DROP = 40.0f;

// UFO
struct UFO {
    float x, y, w, h;
    bool active;
    float timer;
} ufo;

// Audio Helper
void playSoundFX(const char* soundPath) {
    std::string cmd = std::string("afplay \"") + soundPath + "\" &";
    std::system(cmd.c_str());
}

// =====================================================
// Custom 3x5 Pixel Font 
// =====================================================
int font3x5[256][5]; // [ASCII][Row 0..4]

void initFont() {
    for (int i = 0; i < 256; i++) for (int r = 0; r < 5; r++) font3x5[i][r] = 0;

    // Letters
    font3x5['A'][0]=0b010; font3x5['A'][1]=0b101; font3x5['A'][2]=0b111; font3x5['A'][3]=0b101; font3x5['A'][4]=0b101;
    font3x5['B'][0]=0b110; font3x5['B'][1]=0b101; font3x5['B'][2]=0b110; font3x5['B'][3]=0b101; font3x5['B'][4]=0b110;
    font3x5['C'][0]=0b011; font3x5['C'][1]=0b100; font3x5['C'][2]=0b100; font3x5['C'][3]=0b100; font3x5['C'][4]=0b011;
    font3x5['D'][0]=0b110; font3x5['D'][1]=0b101; font3x5['D'][2]=0b101; font3x5['D'][3]=0b101; font3x5['D'][4]=0b110;
    font3x5['E'][0]=0b111; font3x5['E'][1]=0b100; font3x5['E'][2]=0b110; font3x5['E'][3]=0b100; font3x5['E'][4]=0b111;
    font3x5['F'][0]=0b111; font3x5['F'][1]=0b100; font3x5['F'][2]=0b110; font3x5['F'][3]=0b100; font3x5['F'][4]=0b100;
    font3x5['G'][0]=0b011; font3x5['G'][1]=0b100; font3x5['G'][2]=0b101; font3x5['G'][3]=0b101; font3x5['G'][4]=0b011;
    font3x5['H'][0]=0b101; font3x5['H'][1]=0b101; font3x5['H'][2]=0b111; font3x5['H'][3]=0b101; font3x5['H'][4]=0b101;
    font3x5['I'][0]=0b111; font3x5['I'][1]=0b010; font3x5['I'][2]=0b010; font3x5['I'][3]=0b010; font3x5['I'][4]=0b111;
    font3x5['J'][0]=0b001; font3x5['J'][1]=0b001; font3x5['J'][2]=0b001; font3x5['J'][3]=0b101; font3x5['J'][4]=0b111; 
    font3x5['K'][0]=0b101; font3x5['K'][1]=0b101; font3x5['K'][2]=0b110; font3x5['K'][3]=0b101; font3x5['K'][4]=0b101;
    font3x5['L'][0]=0b100; font3x5['L'][1]=0b100; font3x5['L'][2]=0b100; font3x5['L'][3]=0b100; font3x5['L'][4]=0b111;
    font3x5['M'][0]=0b101; font3x5['M'][1]=0b111; font3x5['M'][2]=0b111; font3x5['M'][3]=0b101; font3x5['M'][4]=0b101;
    font3x5['N'][0]=0b110; font3x5['N'][1]=0b101; font3x5['N'][2]=0b101; font3x5['N'][3]=0b101; font3x5['N'][4]=0b101; 
    font3x5['O'][0]=0b111; font3x5['O'][1]=0b101; font3x5['O'][2]=0b101; font3x5['O'][3]=0b101; font3x5['O'][4]=0b111;
    font3x5['P'][0]=0b111; font3x5['P'][1]=0b101; font3x5['P'][2]=0b111; font3x5['P'][3]=0b100; font3x5['P'][4]=0b100;
    font3x5['Q'][0]=0b111; font3x5['Q'][1]=0b101; font3x5['Q'][2]=0b111; font3x5['Q'][3]=0b010; font3x5['Q'][4]=0b011; 
    font3x5['R'][0]=0b111; font3x5['R'][1]=0b101; font3x5['R'][2]=0b110; font3x5['R'][3]=0b101; font3x5['R'][4]=0b101;
    font3x5['S'][0]=0b011; font3x5['S'][1]=0b100; font3x5['S'][2]=0b010; font3x5['S'][3]=0b001; font3x5['S'][4]=0b110;
    font3x5['T'][0]=0b111; font3x5['T'][1]=0b010; font3x5['T'][2]=0b010; font3x5['T'][3]=0b010; font3x5['T'][4]=0b010;
    font3x5['U'][0]=0b101; font3x5['U'][1]=0b101; font3x5['U'][2]=0b101; font3x5['U'][3]=0b101; font3x5['U'][4]=0b111;
    font3x5['V'][0]=0b101; font3x5['V'][1]=0b101; font3x5['V'][2]=0b101; font3x5['V'][3]=0b111; font3x5['V'][4]=0b010; 
    font3x5['W'][0]=0b101; font3x5['W'][1]=0b101; font3x5['W'][2]=0b111; font3x5['W'][3]=0b111; font3x5['W'][4]=0b101;
    font3x5['X'][0]=0b101; font3x5['X'][1]=0b101; font3x5['X'][2]=0b010; font3x5['X'][3]=0b101; font3x5['X'][4]=0b101;
    font3x5['Y'][0]=0b101; font3x5['Y'][1]=0b101; font3x5['Y'][2]=0b111; font3x5['Y'][3]=0b010; font3x5['Y'][4]=0b010;
    font3x5['Z'][0]=0b111; font3x5['Z'][1]=0b001; font3x5['Z'][2]=0b010; font3x5['Z'][3]=0b100; font3x5['Z'][4]=0b111;
    
    // Numbers
    font3x5['0'][0]=0b111; font3x5['0'][1]=0b101; font3x5['0'][2]=0b101; font3x5['0'][3]=0b101; font3x5['0'][4]=0b111;
    font3x5['1'][0]=0b010; font3x5['1'][1]=0b110; font3x5['1'][2]=0b010; font3x5['1'][3]=0b010; font3x5['1'][4]=0b111;
    font3x5['2'][0]=0b111; font3x5['2'][1]=0b001; font3x5['2'][2]=0b111; font3x5['2'][3]=0b100; font3x5['2'][4]=0b111;
    font3x5['3'][0]=0b111; font3x5['3'][1]=0b001; font3x5['3'][2]=0b111; font3x5['3'][3]=0b001; font3x5['3'][4]=0b111;
    font3x5['4'][0]=0b101; font3x5['4'][1]=0b101; font3x5['4'][2]=0b111; font3x5['4'][3]=0b001; font3x5['4'][4]=0b001;
    font3x5['5'][0]=0b111; font3x5['5'][1]=0b100; font3x5['5'][2]=0b111; font3x5['5'][3]=0b001; font3x5['5'][4]=0b111;
    font3x5['6'][0]=0b111; font3x5['6'][1]=0b100; font3x5['6'][2]=0b111; font3x5['6'][3]=0b101; font3x5['6'][4]=0b111;
    font3x5['7'][0]=0b111; font3x5['7'][1]=0b001; font3x5['7'][2]=0b010; font3x5['7'][3]=0b010; font3x5['7'][4]=0b010;
    font3x5['8'][0]=0b111; font3x5['8'][1]=0b101; font3x5['8'][2]=0b111; font3x5['8'][3]=0b101; font3x5['8'][4]=0b111;
    font3x5['9'][0]=0b111; font3x5['9'][1]=0b101; font3x5['9'][2]=0b111; font3x5['9'][3]=0b001; font3x5['9'][4]=0b111;
    
    // Symbols
    font3x5[':'][0]=0b000; font3x5[':'][1]=0b010; font3x5[':'][2]=0b000; font3x5[':'][3]=0b010; font3x5[':'][4]=0b000;
}

// =====================================================
// Initialization Functions
// =====================================================
void initAliens() {
    aliens.clear();
    alienDirectionX = 1.0f;
    float startX = 200.0f;
    float startY = SCREEN_HEIGHT - 300.0f;
    float spacingX = 80.0f;
    float spacingY = 70.0f;
    
    for (int row = 0; row < 5; ++row) {
        glm::vec3 color;
        if (row == 0) color = glm::vec3(0.9f, 0.1f, 0.9f); 
        else if (row < 3) color = glm::vec3(0.1f, 0.9f, 0.9f); 
        else color = glm::vec3(0.9f, 0.9f, 0.1f); 

        for (int col = 0; col < 11; ++col) {
            Alien a;
            a.x = startX + col * spacingX;
            a.y = startY - row * spacingY;
            a.w = 40.0f;
            a.h = 30.0f;
            a.active = true;
            a.color = color;
            aliens.push_back(a);
        }
    }
}

void initObstacles() {
    obstacles.clear();
    glm::vec3 colors[4] = {
        {1.0f, 0.1f, 0.1f}, {0.1f, 1.0f, 0.1f}, {0.3f, 0.5f, 1.0f}, {0.4f, 0.4f, 0.4f} 
    };
    
    float blockW = 12.0f;
    float blockH = 12.0f;
    float centers[4] = {300.0f, 700.0f, 1100.0f, 1500.0f};

    for (int i = 0; i < 4; ++i) {
        float cx = centers[i];
        float startY = 250.0f;
        int grid[4][7] = {
            {0, 1, 1, 1, 1, 1, 0},
            {1, 1, 1, 1, 1, 1, 1},
            {1, 1, 0, 0, 0, 1, 1},
            {1, 1, 0, 0, 0, 1, 1}
        };

        for (int row = 0; row < 4; ++row) {
            for (int col = 0; col < 7; ++col) {
                if (grid[row][col]) {
                    ObstacleBlock ob;
                    ob.w = blockW;
                    ob.h = blockH;
                    ob.x = cx - (3.5f * blockW) + (col * blockW);
                    ob.y = startY + (3 - row) * blockH; 
                    ob.active = true;
                    ob.color = colors[i];
                    obstacles.push_back(ob);
                }
            }
        }
    }
}

void resetGame() {
    score = 0;
    lives = 3;
    playerX = SCREEN_WIDTH / 2.0f;
    playerY = 60.0f;
    bullets.clear();
    ufo.active = false;
    ufo.timer = 15.0f;
    initAliens();
    initObstacles();
    isGameOver = false;
}

// =====================================================
// Callbacks
// =====================================================
void framebuffer_size_callback(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
}

// =====================================================
// Engine Utilities
// =====================================================
unsigned int compileShader(GLenum type, const char* source) {
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cerr << "Shader compilation error:\n" << infoLog << std::endl;
    }
    return shader;
}

unsigned int createShaderProgram(const char* vSrc, const char* fSrc) {
    unsigned int vs = compileShader(GL_VERTEX_SHADER, vSrc);
    unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fSrc);
    unsigned int program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

bool checkAABB(float x1, float y1, float w1, float h1, 
               float x2, float y2, float w2, float h2) {
    return x1 < x2 + w2 && x1 + w1 > x2 && 
           y1 < y2 + h2 && y1 + h1 > y2;
}

// =====================================================
// Draw Helpers
// =====================================================
void drawQuad(unsigned int shaderProgram, unsigned int quadVAO,
              float x, float y, float w, float h,
              float r, float g, float b,
              int modelLoc, int colorLoc) {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(x, y, 0.0f));
    model = glm::scale(model, glm::vec3(w, h, 1.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniform3f(colorLoc, r, g, b);
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void drawPlayer(unsigned int shaderProgram, unsigned int quadVAO, unsigned int triVAO,
                int modelLoc, int colorLoc) {
    // Simple ship: wide flat hull + triangle nose on top

    // Left wing panel
    drawQuad(shaderProgram, quadVAO, playerX - 30.f, playerY,      25.f, 12.f, 0.55f, 0.55f, 0.65f, modelLoc, colorLoc);
    // Right wing panel
    drawQuad(shaderProgram, quadVAO, playerX +  5.f, playerY,      25.f, 12.f, 0.55f, 0.55f, 0.65f, modelLoc, colorLoc);
    // Central hull body
    drawQuad(shaderProgram, quadVAO, playerX - 12.f, playerY,      24.f, 20.f, 0.2f,  0.5f,  1.0f,  modelLoc, colorLoc);

    // Triangle nose (teal)
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(playerX, playerY + 20.f, 0.0f));
    model = glm::scale(model, glm::vec3(24.0f, 20.0f, 1.0f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniform3f(colorLoc, 0.05f, 0.9f, 0.9f);
    glBindVertexArray(triVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void drawUFO(unsigned int shader, unsigned int quadVAO, int modLoc, int colLoc) {
    if (!ufo.active) return;
    drawQuad(shader, quadVAO, ufo.x, ufo.y + 10.0f, ufo.w, 10.0f, 0.9f, 0.2f, 0.2f, modLoc, colLoc);
    drawQuad(shader, quadVAO, ufo.x + ufo.w*0.2f, ufo.y + 20.0f, ufo.w*0.6f, 10.0f, 0.7f, 0.8f, 0.9f, modLoc, colLoc);
    drawQuad(shader, quadVAO, ufo.x + ufo.w*0.1f, ufo.y, ufo.w*0.8f, 10.0f, 1.0f, 1.0f, 1.0f, modLoc, colLoc);
}

// ---------------------------------------------------------
// Pixel Text Rendering
// ---------------------------------------------------------
void drawPixelString(const std::string& str, float startX, float startY, float pixelSize, 
                     unsigned int shader, unsigned int vao, int modLoc, int colLoc, glm::vec3 color) {
    float cursorX = startX;
    
    for (char c : str) {
        if (c == ' ') {
            cursorX += 4 * pixelSize; // Space width
            continue;
        }

        char upperC = std::toupper(c);
        // Draw the 5x3 pixel glyph
        for (int r = 0; r < 5; ++r) {
            int rowBits = font3x5[upperC][r];
            for (int col = 0; col < 3; ++col) {
                // bit trick: col 0 is MSB (0b100), col 2 is LSB (0b001)
                bool isOn = (rowBits & (1 << (2 - col))) != 0;
                if (isOn) {
                    float px = cursorX + col * pixelSize;
                    // font is top-to-bottom. We draw bottom-to-top coordinates.
                    float py = startY + (4 - r) * pixelSize; 
                    drawQuad(shader, vao, px, py, pixelSize, pixelSize, color.r, color.g, color.b, modLoc, colLoc);
                }
            }
        }
        cursorX += 4 * pixelSize; // 3 blocks wide + 1 block space
    }
}


// =====================================================
// Core Logic Updates
// =====================================================
void processInput(GLFWwindow* window, float deltaTime) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (isGameOver) {
        // Handle Game Over interactions
        if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS) {
            resetGame();
        }

        // Restart: click inside the circular button OR press Enter
        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
            double mx, my;
            glfwGetCursorPos(window, &mx, &my);
            // GLFW cursor y=0 is top; ortho y=0 is bottom — flip correctly
            int fbW, fbH;
            glfwGetFramebufferSize(window, &fbW, &fbH);
            double orthoX = mx * (double)SCREEN_WIDTH  / fbW;
            double orthoY = (fbH - my) * (double)SCREEN_HEIGHT / fbH;

            // Circle button centred at (SCREEN_WIDTH/2, 340), radius 55
            double dx = orthoX - SCREEN_WIDTH / 2.0;
            double dy = orthoY - 340.0;
            if (dx*dx + dy*dy <= 55.0*55.0) {
                resetGame();
            }
        }
        return;
    }

    // 4-Way Movement
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        playerX -= PLAYER_SPEED * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        playerX += PLAYER_SPEED * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        playerY -= PLAYER_SPEED * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        playerY += PLAYER_SPEED * deltaTime;

    // Boundary Clamp
    float halfW = PLAYER_WIDTH / 2.0f;
    if (playerX - halfW < 0.0f) playerX = halfW;
    if (playerX + halfW > SCREEN_WIDTH) playerX = SCREEN_WIDTH - halfW;
    if (playerY < 0.0f) playerY = 0.0f;
    if (playerY + PLAYER_HEIGHT > SCREEN_HEIGHT) playerY = SCREEN_HEIGHT - PLAYER_HEIGHT;

    // Shooting
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        double now = glfwGetTime();
        if (now - lastShotTime >= BULLET_COOLDOWN) {
            lastShotTime = now;
            Bullet b;
            b.x = playerX - BULLET_WIDTH / 2.0f;
            b.y = playerY + PLAYER_HEIGHT;
            b.dy = BULLET_SPEED; // Moving UP
            b.active = true;
            bullets.push_back(b);
            playSoundFX("/System/Library/Sounds/Ping.aiff");
        }
    }
}

void updateEntities(float dt) {
    if (isGameOver) return;

    // --- ALIENS ---
    bool hitEdge = false;
    int activeAliens = 0;
    for(const auto& a : aliens) if(a.active) activeAliens++;

    float speedMult = 1.0f + (55.0f - activeAliens) / 15.0f;

    for (auto& a : aliens) {
        if (!a.active) continue;
        a.x += alienDirectionX * BASE_ALIEN_SPEED * speedMult * dt;
        if (a.x < 30.0f || a.x + a.w > SCREEN_WIDTH - 30.0f) {
            hitEdge = true;
        }
    }

    if (hitEdge) {
        alienDirectionX *= -1.0f;
        for (auto& a : aliens) {
            if (!a.active) continue;
            a.y -= ALIEN_DROP;
            // Clamp back inside bounds so the edge check doesn't re-trigger next frame
            if (a.x < 30.0f)                        a.x = 30.0f;
            if (a.x + a.w > SCREEN_WIDTH - 30.0f)   a.x = SCREEN_WIDTH - 30.0f - a.w;
        }
    }

    // Alien Shooting
    if (activeAliens > 0 && rand() % 100 < 1) {
        std::vector<int> candidates;
        for (int col = 0; col < 11; ++col) {
            int lowestIdx = -1;
            float lowestY = 99999.0f;
            for (int row = 0; row < 5; ++row) {
                int i = row * 11 + col;
                if (aliens[i].active && aliens[i].y < lowestY) {
                    lowestY = aliens[i].y;
                    lowestIdx = i;
                }
            }
            if (lowestIdx != -1) candidates.push_back(lowestIdx);
        }

        if (!candidates.empty()) {
            int alienIdx = candidates[rand() % candidates.size()];
            Bullet b;
            b.x = aliens[alienIdx].x + aliens[alienIdx].w / 2.0f - BULLET_WIDTH/2;
            b.y = aliens[alienIdx].y - BULLET_HEIGHT;
            b.dy = -BULLET_SPEED * 0.7f; // Moving DOWN
            b.active = true;
            bullets.push_back(b);
        }
    }

    if (activeAliens <= 0) initAliens();

    // --- UFO ---
    if (!ufo.active) {
        ufo.timer -= dt;
        if (ufo.timer <= 0.0f) {
            ufo.active = true;
            ufo.w = 80.0f;
            ufo.h = 30.0f;
            ufo.x = SCREEN_WIDTH;
            ufo.y = SCREEN_HEIGHT - 80.0f;
            playSoundFX("/System/Library/Sounds/Blow.aiff");
        }
    } else {
        ufo.x -= 250.0f * dt;
        if(ufo.x < -ufo.w) {
            ufo.active = false;
            ufo.timer = 15.0f + (rand() % 10);
        }
        if (rand() % 100 < 2) {
            Bullet b;
            b.x = ufo.x + ufo.w / 2.0f - BULLET_WIDTH/2;
            b.y = ufo.y;
            b.dy = -BULLET_SPEED * 0.8f;
            b.active = true;
            bullets.push_back(b);
        }
    }

    // --- BULLETS & COLLISION ---
    for (auto& b : bullets) {
        if (!b.active) continue;
        b.y += b.dy * dt;
        
        if (b.y > SCREEN_HEIGHT || b.y < 0) {
            b.active = false;
            continue;
        }

        float pLeft = playerX - PLAYER_WIDTH/2;

        if (b.dy > 0) { 
            // Player Bullet
            for (auto& a : aliens) {
                if (a.active && checkAABB(b.x, b.y, BULLET_WIDTH, BULLET_HEIGHT, a.x, a.y, a.w, a.h)) {
                    a.active = false;
                    b.active = false;
                    score += 10;
                    playSoundFX("/System/Library/Sounds/Pop.aiff");
                    break;
                }
            }
            if(!b.active) continue;
            
            if (ufo.active && checkAABB(b.x, b.y, BULLET_WIDTH, BULLET_HEIGHT, ufo.x, ufo.y, ufo.w, ufo.h)) {
                ufo.active = false;
                ufo.timer = 15.0f + (rand() % 10);
                b.active = false;
                score += 50;
                playSoundFX("/System/Library/Sounds/Pop.aiff");
                continue;
            }
        } 
        else {
            // Enemy Bullet
            if (checkAABB(b.x, b.y, BULLET_WIDTH, BULLET_HEIGHT, pLeft, playerY, PLAYER_WIDTH, PLAYER_HEIGHT)) {
                b.active = false;
                lives--;
                playSoundFX("/System/Library/Sounds/Pop.aiff");
                if (lives <= 0) {
                    isGameOver = true;
                }
                continue;
            }
        }

        // Obstacles
        for (auto& ob : obstacles) {
            if (ob.active && checkAABB(b.x, b.y, BULLET_WIDTH, BULLET_HEIGHT, ob.x, ob.y, ob.w, ob.h)) {
                ob.active = false;
                b.active = false;
                break;
            }
        }
    }

    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet& b){ return !b.active; }), bullets.end());
}


// =====================================================
// MAIN
// =====================================================
int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Galacta | Final Project", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    unsigned int shaderProgram = createShaderProgram(vertexShaderSource, fragmentShaderSource);
    glUseProgram(shaderProgram);

    int projLoc  = glGetUniformLocation(shaderProgram, "projection");
    int modelLoc = glGetUniformLocation(shaderProgram, "model");
    int colorLoc = glGetUniformLocation(shaderProgram, "color");

    glm::mat4 projection = glm::ortho(0.0f, (float)SCREEN_WIDTH, 0.0f, (float)SCREEN_HEIGHT, -1.0f, 1.0f);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

    // Geometry
    float quadVertices[] = { 0.f,0.f, 1.f,0.f, 1.f,1.f, 0.f,0.f, 1.f,1.f, 0.f,1.f };
    unsigned int quadVAO, quadVBO;
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    float triVertices[] = { -0.5f,0.f, 0.5f,0.f, 0.0f,1.0f };
    unsigned int triVAO, triVBO;
    glGenVertexArrays(1, &triVAO);
    glGenBuffers(1, &triVBO);
    glBindVertexArray(triVAO);
    glBindBuffer(GL_ARRAY_BUFFER, triVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triVertices), triVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    initFont();
    srand((unsigned int)time(NULL));
    resetGame();

    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    // RENDER LOOP
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, deltaTime);
        updateEntities(deltaTime);

        glClearColor(0.05f, 0.05f, 0.1f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Core UI Drawing
        drawPixelString("SCORE:" + std::to_string(score), 50.0f, SCREEN_HEIGHT - 60.0f, 10.0f, shaderProgram, quadVAO, modelLoc, colorLoc, glm::vec3(1.f, 1.f, 1.f));
        drawPixelString("LIVES:" + std::to_string(lives), SCREEN_WIDTH - 300.0f, SCREEN_HEIGHT - 60.0f, 10.0f, shaderProgram, quadVAO, modelLoc, colorLoc, glm::vec3(0.1f, 1.0f, 0.1f));

        if (!isGameOver) {
            // Entities
            drawPlayer(shaderProgram, quadVAO, triVAO, modelLoc, colorLoc);
            
            for (const auto& b : bullets) {
                glm::vec3 c = (b.dy > 0) ? glm::vec3(0.1f, 1.f, 0.1f) : glm::vec3(1.f, 0.4f, 0.f); 
                drawQuad(shaderProgram, quadVAO, b.x, b.y, BULLET_WIDTH, BULLET_HEIGHT, c.r, c.g, c.b, modelLoc, colorLoc);
            }
            
            for (const auto& a : aliens) {
                if (a.active) drawQuad(shaderProgram, quadVAO, a.x, a.y, a.w, a.h, a.color.r, a.color.g, a.color.b, modelLoc, colorLoc);
            }
            
            drawUFO(shaderProgram, quadVAO, modelLoc, colorLoc);
            
            for (const auto& ob : obstacles) {
                if (ob.active) drawQuad(shaderProgram, quadVAO, ob.x, ob.y, ob.w, ob.h, ob.color.r, ob.color.g, ob.color.b, modelLoc, colorLoc);
            }

        } else {
            // GAME OVER SCREEN — black fade
            drawQuad(shaderProgram, quadVAO, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0.0f, 0.0f, 0.0f, modelLoc, colorLoc);

            // "GAME OVER" big pixel text
            std::string goStr = "GAME OVER";
            float pixelSize = 35.0f;
            float textW = goStr.length() * (4 * pixelSize) - pixelSize;
            drawPixelString(goStr, (SCREEN_WIDTH - textW) / 2.0f, SCREEN_HEIGHT / 2.0f + 100.0f, pixelSize, shaderProgram, quadVAO, modelLoc, colorLoc, glm::vec3(1.0f, 0.2f, 0.2f));

            // Final score below
            std::string scStr = "SCORE " + std::to_string(score);
            float scW = scStr.length() * (4 * 14.0f) - 14.0f;
            drawPixelString(scStr, (SCREEN_WIDTH - scW) / 2.0f, SCREEN_HEIGHT / 2.0f + 20.0f, 14.0f, shaderProgram, quadVAO, modelLoc, colorLoc, glm::vec3(1.0f, 0.9f, 0.1f));

            // ── Circular-arrow restart button ──────────────────
            // Round button background circle approximated with pixel squares
            const float BTN_CX = SCREEN_WIDTH / 2.0f;
            const float BTN_CY = 340.0f;
            const float BTN_R  = 55.0f;
            const float P      = 14.0f; // pixel block size

            // Draw filled circle using pixel grid
            for (float gy = -BTN_R; gy < BTN_R; gy += P) {
                for (float gx = -BTN_R; gx < BTN_R; gx += P) {
                    float cx2 = gx + P/2.0f, cy2 = gy + P/2.0f;
                    if (cx2*cx2 + cy2*cy2 <= BTN_R*BTN_R) {
                        drawQuad(shaderProgram, quadVAO, BTN_CX + gx, BTN_CY + gy, P, P, 0.15f, 0.55f, 0.15f, modelLoc, colorLoc);
                    }
                }
            }

            // Arrow arc (thick ring pixels, right semi-circle only)
            float arcR = BTN_R * 0.55f;
            for (float ang = 30.0f; ang <= 330.0f; ang += 15.0f) {
                float rad = ang * 3.14159f / 180.0f;
                float ax = BTN_CX + cos(rad) * arcR - P/2.0f;
                float ay = BTN_CY + sin(rad) * arcR - P/2.0f;
                drawQuad(shaderProgram, quadVAO, ax, ay, P, P, 0.2f, 1.0f, 0.2f, modelLoc, colorLoc);
            }
            // Arrowhead tip pointing right-upward (~30 deg)
            float tipAng = 30.0f * 3.14159f / 180.0f;
            float tipX = BTN_CX + cos(tipAng) * arcR;
            float tipY = BTN_CY + sin(tipAng) * arcR;
            // small triangle arrow using two thick quads
            drawQuad(shaderProgram, quadVAO, tipX - P,      tipY + 0.f,  P*2, P, 0.2f, 1.0f, 0.2f, modelLoc, colorLoc);
            drawQuad(shaderProgram, quadVAO, tipX - P/2.0f, tipY - P,    P*2, P, 0.2f, 1.0f, 0.2f, modelLoc, colorLoc);

            // Hint text below button
            std::string hint = "PRESS ENTER";
            float hintW = hint.length() * (4 * 8.0f) - 8.0f;
            drawPixelString(hint, (SCREEN_WIDTH - hintW) / 2.0f, BTN_CY - BTN_R - 30.0f, 8.0f, shaderProgram, quadVAO, modelLoc, colorLoc, glm::vec3(0.5f, 0.5f, 0.5f));
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &quadVBO);
    glDeleteVertexArrays(1, &triVAO);
    glDeleteBuffers(1, &triVBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}
