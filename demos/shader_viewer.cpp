// Small viewer written for the demos. It draws a teapot with each of the
// original shader pairs in courses/computer-graphics-1/07-shaders.
#include <GL/glew.h>
#include <GL/glut.h>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
static const char* names[] = {"basic", "checker", "light", "Gouraud", "Phong"};
static GLuint prog[5];
static std::string slurp(const std::string& f) { std::ifstream i(f.c_str()); std::stringstream s; s << i.rdbuf(); return s.str(); }
static GLuint sh(GLenum t, const std::string& f) {
    std::string src = "#version 120\n" + slurp(f); const char* c = src.c_str();
    GLuint s = glCreateShader(t); glShaderSource(s, 1, &c, 0); glCompileShader(s);
    GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char l[2000]; glGetShaderInfoLog(s, 2000, 0, l); fprintf(stderr, "%s:\n%s\n", f.c_str(), l); }
    return s;
}
static void f1(GLuint p, const char* n, float v) { glUniform1f(glGetUniformLocation(p, n), v); }
static void f3(GLuint p, const char* n, float a, float b, float c) { glUniform3f(glGetUniformLocation(p, n), a, b, c); }
static void m4(GLuint p, const char* n, const float* m) { glUniformMatrix4fv(glGetUniformLocation(p, n), 1, GL_FALSE, m); }
static void draw() {
    glClearColor(.08f, .08f, .1f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); glEnable(GL_DEPTH_TEST);
    float ex = 0, ey = 90, ez = 170;
    for (int i = 0; i < 5; i++) {
        glViewport(i * 300, 0, 300, 300); GLuint p = prog[i]; glUseProgram(p);
        float M[16], N[16], MVP[16];
        glMatrixMode(GL_MODELVIEW); glLoadIdentity(); glRotatef(-25, 0, 1, 0); glGetFloatv(GL_MODELVIEW_MATRIX, M);
        for (int k = 0; k < 16; k++) N[k] = M[k];
        glLoadIdentity(); gluPerspective(45, 1, 1, 1000); gluLookAt(ex, ey, ez, 0, 0, 0, 0, 1, 0); glMultMatrixf(M); glGetFloatv(GL_MODELVIEW_MATRIX, MVP);
        m4(p, "mvp", MVP); m4(p, "model", M); m4(p, "normal_model", N);
        f3(p, "light_position", 120, 160, 140); f3(p, "light_color", 1, .75f, .4f); f3(p, "eye", ex, ey, ez);
        f1(p, "Ka", .3f); f3(p, "Ia", .3f, .4f, .6f); f1(p, "Kd", .8f); f3(p, "Ii", .9f, .9f, .9f); f1(p, "Ks", .9f); f1(p, "glossiness", 24);
        glColor3f(.95f, .6f, .2f); glFrontFace(GL_CW); glutSolidTeapot(45); glFrontFace(GL_CCW);
    }
    glutSwapBuffers();
}
int main(int c, char** v) {
    glutInit(&c, v); glutInitDisplayMode(GLUT_RGB | GLUT_DEPTH | GLUT_DOUBLE); glutInitWindowSize(1500, 300); glutCreateWindow("Shaders"); glewInit();
    for (int i = 0; i < 5; i++) {
        prog[i] = glCreateProgram(); std::string b = std::string("shaders/") + names[i];
        glAttachShader(prog[i], sh(GL_VERTEX_SHADER, b + ".vs")); glAttachShader(prog[i], sh(GL_FRAGMENT_SHADER, b + ".ps")); glLinkProgram(prog[i]);
        GLint ok; glGetProgramiv(prog[i], GL_LINK_STATUS, &ok); if (!ok) { char l[2000]; glGetProgramInfoLog(prog[i], 2000, 0, l); fprintf(stderr, "%s link: %s\n", names[i], l); }
    }
    glutDisplayFunc(draw); glutIdleFunc(draw); glutMainLoop();
}
