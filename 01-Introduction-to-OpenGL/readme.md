# Tutorial on OpenGL
The tutorial is distributed in 5 parts.

## PART 1 : Check cpp setup

``` cpp
#include "config.h"
using namespace std;

int main(){

    cout << "Hello world!" << endl;

    return 0;
}
```

## PART 2 : Check whether screen is visible

``` cpp
#include "config.h"
using namespace std;


int main(){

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


    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
    }

    glfwTerminate();

    return 0;
}
```
## PART 3 : Check whether shaders are readable
``` cpp
#include "config.h"
using namespace std;

int main(){
    ifstream file;
    string line;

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

    // Opeining a file (Check once before making `make_module() and make_shader()`)
    file.open("../src/shaders/vertex.txt");
    while(getline(file, line)){
        cout << line << endl;
    }

    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
    }

    glfwTerminate();

    return 0;
}
```
## PART 4 : Sending Shader code to GPU
``` cpp
#include "config.h"
using namespace std;

// Function that makes a shader module by taking the shader path
unsigned int make_module(const string& filepath, unsigned int module_type){
    ifstream file;
    stringstream bufferedLines;
    string line;

    // Read shader code line by line
    file.open(filepath);
    while(getline(file, line)){
        bufferedLines << line << "\n";
    }
    string shaderSource = bufferedLines.str();
    // Instead of printing now we are dumping it into a mega string.

    // Convert from cpp stl to c character style pointer
    const char* shaderSrc = shaderSource.c_str();
    bufferedLines.str("");
    file.close();

    // Compile the shader module
    unsigned int shaderModule = glCreateShader(module_type); // Create a shader module of specified type
    glShaderSource(shaderModule, 1, &shaderSrc, NULL); // Attach source code to shader module
    glCompileShader(shaderModule); // Compile it

    // Code to check whether it compiled or not
    int success;
    glGetShaderiv(shaderModule, GL_COMPILE_STATUS, &success); // Get Shader Integer Value 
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
    // Modules are now compiled

    // Attach modules one by one
    unsigned int shader = glCreateProgram();
    for (unsigned int shaderModule : modules) {
        glAttachShader(shader, shaderModule);
    } 
    // Link the modules together
    glLinkProgram(shader);

    // Code to check whether it linked or not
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

    // Creating shaders
    unsigned int shader = make_shader(
        "../src/shaders/vertex.txt", 
        "../src/shaders/fragment.txt"
    );

    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shader); // We use shader every frame as it's a good habit. We probably make shaders in future which coordinate with each other every frame
        glfwSwapBuffers(window);
    }

    glDeleteProgram(shader);
    glfwTerminate();

    return 0;
}
```

## PART 5 : Sending Data to GPU
``` cpp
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
```

## Other Information

### Initial Setup
- You must have the usual setup for cpp
- You must downlaod cmake from here: https://cmake.org/ (For windows : Windows x64 Installer)
- Check `cmake --version`
- Add extensions to your VS Code: `CMake Tools` and `CMake`
- `Ctrl+Shift+P` and search for cmake configuration and select a suitable compiler. 
- The click on build button on bottom of the VS Code and It should print "Hello world" without errors

### Setting up glfw
- Visit https://www.glfw.org/download.html and download 64-bit Windows/macOS binaries
- Pick up the `GLFW` folder from the downloaded file and paste it i dependencies
- For any error make sure that you have an updated version of gcc available and you are using the correct compiler for cmake.
- You can reset cmake extension tool state for troubleshooting. (`ctrl+shift+P`) 

### Reference link: [link](https://youtube.com/playlist?list=PLn3eTxaOtL2PHxN8EHf-ktAcN-sGETKfw&si=4IFZ-JdjXBlYoHmC)