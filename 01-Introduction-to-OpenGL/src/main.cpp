#include "config.h"
#include "triangle_mesh.h"
using namespace std;

// Function that makes a shader module by taking the shader path
unsigned int make_module(const string& filepath, unsigned int module_type){
    ifstream file;
    stringstream bufferedLines;
    string line;

    file.open(filepath);
    while(getline(file, line)){
        bufferedLines << line << "\n";
    }
    string shaderSource = bufferedLines.str();
    // Instead of printing now we are dumping it into a mega string.

    const char* shaderSrc = shaderSource.c_str();
    bufferedLines.str("");
    file.close();

    unsigned int shaderModule = glCreateShader(module_type);
    glShaderSource(shaderModule, 1, &shaderSrc, NULL);
    glCompileShader(shaderModule);

    int success;
    glGetShaderiv(shaderModule, GL_COMPILE_STATUS, &success);
    if(!success){
        char errorLog[1024];
        glGetShaderInfoLog(shaderModule, 1024, NULL, errorLog);
        cout << "Shader module compilation error: " << errorLog << endl;
    }
    return shaderModule;
}

// Function that makes the actual program
unsigned int make_shader(const string& vertex_filepath, const string& fragment_filepath) {

    vector<unsigned int> modules;
    modules.push_back(make_module(vertex_filepath, GL_VERTEX_SHADER));
    modules.push_back(make_module(fragment_filepath, GL_FRAGMENT_SHADER));

    unsigned int shader = glCreateProgram();
    for (unsigned int shaderModule : modules) {
        glAttachShader(shader, shaderModule);
    }
    glLinkProgram(shader);

    int success;
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if(!success){
        char errorLog[1024];
        glGetProgramInfoLog(shader, 1024, NULL, errorLog);
        cout << "Shader Linking error: " << errorLog << endl;
    }

    for (unsigned int shaderModule : modules) {
        glDeleteShader(shaderModule);
    }

    return shader;

}

int main(){
    ifstream file;
    string line;

    // Opeining a file (Check once before making `make_module() and make_shader()`)
    // file.open("../src/shaders/vertex.txt");
    // while(getline(file, line)){
    //     cout << line << endl;
    // }

    cout << "Hello world!" << endl;
    GLFWwindow* window; // Pointer to the application window

    if(!glfwInit()){
        cout << "GLFW could not start!" << endl;
        return -1;
    }

    window = glfwCreateWindow(640,480,"First window", NULL, NULL);
    glfwMakeContextCurrent(window); // OpenGL context is State Container (GPU workspace)

    // Load OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        glfwTerminate();
        return -1;
    }

    
    glClearColor(0.25f, 0.5f,0.75f, 1.0f);

    TriangleMesh* triangle = new TriangleMesh();

    unsigned int shader = make_shader(
        "../src/shaders/vertex.txt", 
        "../src/shaders/fragment.txt"
    );

    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shader);
        triangle->draw();
        glfwSwapBuffers(window);
    }

    glDeleteProgram(shader);
    glfwTerminate();

    return 0;
}

