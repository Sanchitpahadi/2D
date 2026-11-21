#pragma once
#ifndef SHADER_H
#define SHADER_H

#include <Glad/glad.h>


#include <glm/glm.hpp> 
#include <glm/gtc/matrix_transform.hpp> 
#include <glm/gtc/type_ptr.hpp> 



#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
        /*
        
        catch (std::ifstream::failure& e)
        {
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " 
            << vertexPath << " | " << fragmentPath << std::endl;
        }
        
        */
class Shader
{
public:
    unsigned int ID ;
    Shader()
    {
    }
          

   void Init(const char* vertexPath, const char* fragmentPath)
    {
        std::string vertexCode;
        std::string fragmentCode;
        std::ifstream vShaderFile;
        std::ifstream fShaderFile;

        vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try
        {
            vShaderFile.open(vertexPath);
            fShaderFile.open(fragmentPath);
            std::stringstream vShaderStream, fShaderStream;
            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();
            vShaderFile.close();
            fShaderFile.close();
            vertexCode = vShaderStream.str();
            fragmentCode = fShaderStream.str();
        }
        catch (std::ifstream::failure& e)
        {
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
        }

        const char* vShaderCode = vertexCode.c_str();
        const char* fShaderCode = fragmentCode.c_str();
        unsigned int vertex, fragment;
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vShaderCode, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, "VERTEX");
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT");
        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);
        checkCompileErrors(ID, "PROGRAM");

        glDeleteShader(vertex);
        glDeleteShader(fragment);
        m_UniformLocationCache.clear();
    }

    void use() const
    {
        if (ID == 0) {
            std::cerr << "ERROR: Shader not initialized. Call Init() first!" << std::endl;
            return;
        }
        glUseProgram(ID);
    }

    int GetUniformLocation(const std::string& name) const
    {
        if (ID == 0) return -1;
        auto it = m_UniformLocationCache.find(name);
        if (it != m_UniformLocationCache.end())
            return it->second;

        int location = glGetUniformLocation(ID, name.c_str());
        m_UniformLocationCache[name] = location;
        return location;
    }

    void setMat4(const std::string& name, const glm::mat4& mat) const
    {
        int loc = GetUniformLocation(name);
        if (loc != -1) glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(mat));
    }

    void setVec3(const std::string& name, const glm::vec3& value) const
    {
        int loc = GetUniformLocation(name);
        if (loc != -1) glUniform3fv(loc, 1, glm::value_ptr(value));
    }

    void setInt(const std::string& name, int value) const
    {
        int loc = GetUniformLocation(name);
        if (loc != -1) glUniform1i(loc, value);
    }

    void setBool(const std::string& name, bool value) const
    {
        int loc = GetUniformLocation(name);
        if (loc != -1) glUniform1i(loc, (int)value);
    }

    void setFloat(const std::string& name, float value) const
    {
        int loc = GetUniformLocation(name);
        if (loc != -1) glUniform1f(loc, value);
    }

    void setVec2(const std::string& name, const glm::vec2& value) const
    {
        int loc = GetUniformLocation(name);
        if (loc != -1) glUniform2fv(loc, 1, glm::value_ptr(value));
    }

    void setVec4(const std::string& name, const glm::vec4& value) const
    {
        int loc = GetUniformLocation(name);
        if (loc != -1) glUniform4fv(loc, 1, glm::value_ptr(value));
    }

    inline unsigned int GetShaderProgram() const { return ID; }

private:
    mutable std::unordered_map<std::string, int> m_UniformLocationCache;

    void checkCompileErrors(unsigned int shader, std::string type)
    {
        int success;
        char infoLog[1024];
        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
    }
};
#endif