#ifndef ORBITLINE_H
#define ORBITLINE_H

#include <vector>

class OrbitLine {
    public:
        // Constructor 
        OrbitLine();

        // Methods
        void draw();
    private:
        unsigned int VAO;
        unsigned int VBO;
        std::vector<float> orbitVerts;
        int segments = 128;
 };

#endif
