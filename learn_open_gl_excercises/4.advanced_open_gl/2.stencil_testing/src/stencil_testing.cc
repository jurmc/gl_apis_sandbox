#include "shader.h"

#include "glad/glad.h"

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#include <iostream>
#include <memory>

static float vertices[] = {
    /* coords,         rgb              uv  */
     0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
    -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
    -0.5f,  0.5f, 0.0f,   0.0f, 1.0f, 1.0f,   0.0f, 1.0f,
};

static unsigned int indices[] = {
    0, 1, 2, // first triangle
    0, 2, 3, // second triangle
};

static struct {
    int width;
    int height;
    std::unique_ptr<Shader> shdr;
    std::unique_ptr<Shader> shdr_outline;
} state;

void draw_cube(glm::vec3 pos, float scale, const glm::mat4& vp);
void draw_floor(const glm::mat4& vp);

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

void window_resize_cb(GLFWwindow* window, int width, int height) {
    state.width = width;
    state.height = height;
    glViewport(0, 0, state.width, state.height);
}

int main(void) {
    state.width = 800;
    state.height = 640;

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(state.width, state.height, "LearnOpenGL", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetWindowSizeCallback(window, window_resize_cb);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, state.width, state.height);

    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    unsigned int EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3*sizeof(float)));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    // Texture
    int w, h, n;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *img_data = stbi_load("/home/jurmc/assets/mettex.jpg", &w, &h, &n, 0);
    if (NULL == img_data) {
        std::cout << "Cannot load image\n";
        glfwTerminate();
        return -1;
    }
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, img_data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(img_data);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_STENCIL_TEST);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    state.shdr = std::make_unique<Shader>("shdr/st.vs", "shdr/st.fs");
    state.shdr_outline = std::make_unique<Shader>("shdr/st.vs", "shdr/st_outline.fs");

    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

        const float aspect_ratio = (float)state.width/(float)state.height;
        glm::mat4 p = glm::perspective(glm::radians(60.0f), aspect_ratio, 0.01f, 10.0f);
        glm::mat4 v = glm::lookAt(
                glm::vec3(-2.0f, 1.5f, 4.5f),
                glm::vec3(0.0f, 0.0f, 0.0f),
                glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 vp = p * v;

        state.shdr->use();
        glBindVertexArray(VAO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

        // prepare stencil buffer
        glStencilMask(0xff);
        glStencilFunc(GL_ALWAYS, 1, 0xff);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
        draw_cube(glm::vec3(-1.0f, 0.0f, 0.0f), 1.0f, vp);

        // draw outline (using previously prepared stencil buffer)
        state.shdr_outline->use();
        glStencilMask(0x00);
        glStencilFunc(GL_NOTEQUAL, 1, 0xff);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
        draw_cube(glm::vec3(-1.0f, 0.0f, 0.0f), 1.1f, vp);

        // revert to normal rendering (without outline)
        glStencilFunc(GL_ALWAYS, 1, 0xff);
        state.shdr->use();
        draw_cube(glm::vec3(1.5f, 0.0f, -1.0f), 1.0f, vp);
        draw_floor(vp);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void draw_cube(glm::vec3 pos, float scale, const glm::mat4& vp) {
    static const glm::mat4 ident = glm::mat4(1.0f);
    const glm::mat4 cube_translation = glm::translate(ident, pos);
    const glm::mat4 cube_scale = glm::scale(ident, glm::vec3(scale));
    const glm::mat4 model = cube_translation * cube_scale;

    static const glm::mat4 rx = glm::rotate(ident, glm::radians(90.0f), glm::vec3(1.0, 0.0, 0.0));
    static const glm::mat4 ry = glm::rotate(ident, glm::radians(90.0f), glm::vec3(0.0, 1.0, 0.0));

    static const glm::mat4 m_front = glm::translate(ident, glm::vec3(0.0f, 0.0f, 0.5f));
    static const glm::mat4 m_back = glm::translate(ident, glm::vec3(0.0f, 0.0f, -0.5f));
    static const glm::mat4 m_left = glm::translate(ident, glm::vec3(-0.5f, 0.0f, 0.0f)) * ry;
    static const glm::mat4 m_right = glm::translate(ident, glm::vec3(0.5f, 0.0f, 0.0f)) * ry;
    static const glm::mat4 m_up = glm::translate(ident, glm::vec3(0.0f, 0.5f, 0.0f)) * ry * rx;
    static const glm::mat4 m_down = glm::translate(ident, glm::vec3(0.0f, -0.5f, 0.0f)) * ry * rx;

    state.shdr->setMat4("mvp", vp * model * m_front);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    state.shdr->setMat4("mvp", vp * model * m_back);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    state.shdr->setMat4("mvp", vp * model * m_left);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    state.shdr->setMat4("mvp", vp * model * m_right);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    state.shdr->setMat4("mvp", vp * model * m_up);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    state.shdr->setMat4("mvp", vp * model * m_down);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void draw_floor(const glm::mat4& vp) {
    static const glm::mat4 ident = glm::mat4(1.0f);
    glm::mat4 t = glm::translate(ident, glm::vec3(0.0f, -1.0f, 0.0f));
    glm::mat4 s = glm::scale(ident, glm::vec3(4.0f, 4.0f, 4.0f));
    glm::mat4 r = glm::rotate(ident, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));

    glm::mat4 m = t * s * r;
    state.shdr->setMat4("mvp", vp * m);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
