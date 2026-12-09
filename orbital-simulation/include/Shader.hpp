/*
 * Module: CS51012 - GPU Programming and Real-Time Rendering
 * Assignment: Individual Program
 * File: Shader.hpp
 * Author: Dylan Mwakasekele
 * Description: Reads GLSL vertex and fragment shader source files from disk,
 *              compiles and links them into an OpenGL shader program, and provides
 *              helper methods for uploading uniform variables.
 * References: https://learnopengl.com/Getting-started/Shaders
 */

#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

const std::string ERROR_LINE = "\n -- --------------------------------------------------- -- ";

class Shader {
    public:
        unsigned int ID; // OpenGL Shader Program handle

        // Constructor: loads vertex and fragment GLSL source files, compiles both stages,
        // and links them into a single GPU shader program
        Shader(const char* vertexPath, const char* fragmentPath) {
            std::string vertexCode;
            std::string fragmentCode;
            std::ifstream vShaderFile;
            std::ifstream fShaderFile;

            // Enable file stream exceptions on read failure
            vShaderFile.exceptions(std::ifstream::failbit | std::fstream::badbit);
            fShaderFile.exceptions(std::ifstream::failbit | std::fstream::badbit);

            try {
                // Open shader source files and read contents into string streams
                vShaderFile.open(vertexPath);
                fShaderFile.open(fragmentPath);
                std::stringstream vShaderStream, fShaderStream;

                vShaderStream << vShaderFile.rdbuf();
                fShaderStream << fShaderFile.rdbuf();

                vertexCode = vShaderStream.str();
                fragmentCode = fShaderStream.str();
            }
            catch (std::ifstream::failure& e) {
                std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
            }

            const char* vShaderCode = vertexCode.c_str();
            const char* fShaderCode = fragmentCode.c_str();

            // Compile shader stages
            unsigned int vertex, fragment;

            // Compile Vertex Shader
            vertex = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vertex, 1, &vShaderCode, NULL);
            glCompileShader(vertex);
            checkCompileErrors(vertex, "VERTEX");

            // Compile Fragment Shader
            fragment = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragment, 1, &fShaderCode, NULL);
            glCompileShader(fragment);
            checkCompileErrors(fragment, "FRAGMENT");

            // Link compiled stages into the final Shader Program
            ID = glCreateProgram();
            glAttachShader(ID, vertex);
            glAttachShader(ID, fragment);
            glLinkProgram(ID);
            checkCompileErrors(ID, "PROGRAM");
        }

        // Binds this shader program as the active OpenGL rendering pipeline
        void use() {
            glUseProgram(ID);
        }

        // Uploads an integer uniform (e.g. texture sampler unit or light count)
        void setInt(const std::string &name, int value) const {
            glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
        }

        // Uploads a single-precision float uniform
        void setFloat(const std::string &name, float value) const {
            glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
        }

        // Uploads a 3-component floating-point vector uniform
        void setVec3(const std::string &name, const glm::vec3 &value) const {
            glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
        }

        // Uploads a 4-component floating-point vector uniform
        void setVec4(const std::string &name, const glm::vec4 &value) const {
            glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
        }

        // Uploads a 4x4 transformation matrix uniform in column-major order
        void setMat4(const std::string &name, const glm::mat4 &mat) const {
            glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
        }

        // Uploads a boolean toggle uniform as an integer (0 or 1)
        void setBool(const std::string &name, bool value) const {
            glUniform1i(glGetUniformLocation(ID, name.c_str()), static_cast<int>(value));
        }

    private: 
        // Queries OpenGL shader compilation or program linking status and prints any error logs
        void checkCompileErrors(unsigned int shader, std::string type) {
            int success;
            char infoLog[1024];
            if (type != "PROGRAM") {
                glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
                if (!success) {
                    glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                    std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << ERROR_LINE << std::endl;
                }
            } else {
                glGetProgramiv(shader, GL_LINK_STATUS, &success);
                if (!success) {
                    glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                    std::cerr << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << ERROR_LINE << std::endl;
                }
            }
        }
};

#endif
