#include <bits/stdc++.h>
using namespace std;

ofstream gcode("cube_slow.gcode");
float e = 0.0f;

float calcE(float line){
    float nozzleWidth=0.4f;
    float layerHeight=0.2f;
    float filamentDiameter=1.75f;

    float extrusionArea=nozzleWidth*layerHeight;
    float filamentArea=3.1416f*pow(filamentDiameter/2.0f,2);

    float extrusionAmount=(extrusionArea*line)/filamentArea;

    return extrusionAmount;
}


void drawPerimeter(float xstart, float ystart, float squareSize, float infillSpacing){
        gcode << "G1 X" << xstart << " Y" << ystart << " F1500\n";
        gcode << "G1 X" << xstart+squareSize << " Y" << ystart << " E" << (e+=calcE(squareSize)) << "\n";
        gcode << "G1 X" << xstart+squareSize << " Y" << ystart+squareSize << " E" << (e+=calcE(squareSize)) << "\n";
        gcode << "G1 X" << xstart << " Y" << ystart+squareSize << " E" << (e+=calcE(squareSize)) << "\n";
        gcode << "G1 X" << xstart << " Y" << ystart << " E" << (e+=calcE(squareSize)) << "\n";
        gcode << "G1 X" << xstart+infillSpacing << " Y" << ystart+infillSpacing << " F1500"<< "\n";
}

void fillSquare(float xstart, float ystart, float squareSize, float infillSpacing){
    gcode << "G1 X" << xstart << " Y" << ystart << " F1500\n";
    int cnt=0;
    for (float y = infillSpacing; abs(y) < abs(squareSize)-abs(infillSpacing); y += infillSpacing) {
        cnt++;
        if(cnt%2) {
            gcode << "G1 X" << xstart+infillSpacing << " Y" << ystart+y << " E" << (e+=calcE(abs(infillSpacing))) << "\n";
            gcode << "G1 X" << xstart+squareSize-infillSpacing << " Y" << ystart+y << " E" << (e += calcE(abs(squareSize) -2*abs(infillSpacing))) << "\n";
        } else {
            gcode << "G1 X" << xstart+squareSize-infillSpacing << " Y" << ystart+y << " E" << (e+=calcE(abs(infillSpacing))) << "\n";
            gcode << "G1 X" << xstart+infillSpacing << " Y" << ystart+y << " E" << (e += calcE(abs(squareSize)-2*abs(infillSpacing))) << "\n";
        }
    }
}

int main() {

    // Parameters
    float squareSize = 20.0f;
    float layerHeight = 0.2f;
    float infillSpacing = 0.4f;
    //float extrusionPerMM = 0.045f; // Approximate multiplier
    float z = layerHeight;

    gcode << fixed << setprecision(4);

    gcode << "G21 ; mm units\n";
    gcode << "G90 ; Absolute positioning\n";
    gcode << "G28 ; Home axes\n";
    gcode << "G92 E0 ; Reset extruder\n";
    int cnt1=0;
    for(z;z<squareSize;z+=layerHeight){
        cnt1++;
        gcode << "G1 Z" << z << " F300 ; Move to layer height\n";
        drawPerimeter(0,0,squareSize,infillSpacing);

        fillSquare(0,0,squareSize,infillSpacing);
    }

    // Footer
    gcode << "G1 Z5 F300 ; Lift head\n";
    gcode << "M104 S0 ; Hotend off\n";
    gcode << "M140 S0 ; Bed off\n";
    gcode << "M84 ; Motors off\n";

    gcode.close();
    cout << "G-code written to cube_slow.gcode\n";

    return 0;
}
