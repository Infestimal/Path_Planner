#pragma once

#include <cmath>
#include <vector>

using namespace std;


// This file is the same on my robotics stack as this project, as they both need a bezier curve to function.
struct Point {
    double x;
    double y;
};

class Bezier {
private:  
    Point handles[4];  
public:
     double arc_length;
    Bezier(double x1, double y1,
           double x2, double y2,
           double x3, double y3,
           double x4, double y4)
    {
        handles[0] = {x1, y1};
        handles[1] = {x2, y2};
        handles[2] = {x3, y3};
        handles[3] = {x4, y4};
        Total_Arc_Length();
       
    }

    Point getHandle(int index) const {
    return handles[index];
    }

    void setHandle(int index, double x, double y) {
        if (index < 0 || index >= 4) {
         return;
        }

        handles[index] = {x, y};

        Total_Arc_Length();
    }

    // Uses the default formula for a bezier curve to get the point.
    Point GeneratePoint(double t) const {
    double x = pow(1 - t, 3) * handles[0].x+ 3 * pow(1 - t, 2) * t * handles[1].x+ 3 * (1 - t) * pow(t, 2) * handles[2].x + pow(t, 3) * handles[3].x;
    double y = pow(1 - t, 3) * handles[0].y+ 3 * pow(1 - t, 2) * t * handles[1].y+ 3 * (1 - t) * pow(t, 2) * handles[2].y+ pow(t, 3) * handles[3].y;
            return {x, y};
    }
    // Uses the derived formula for a bezier curve to get velocity at the point.
    Point derivative(double t) const {
        double x = 3 * pow(1 - t, 2) * (handles[1].x - handles[0].x)+ 6 * (1 - t) * t * (handles[2].x - handles[1].x)+ 3 * pow(t, 2) * (handles[3].x - handles[2].x);


        double y = 3 * pow(1 - t, 2) * (handles[1].y - handles[0].y)+ 6 * (1 - t) * t * (handles[2].y - handles[1].y)+ 3 * pow(t, 2) * (handles[3].y - handles[2].y);


        return {x, y};
    }
    // Uses the derived formula for a bezier curve to get the acceleration at a point
   Point secondDerivative(double t) const {
    double x = 6 * (handles[2].x - 2*handles[1].x + handles[0].x)+ 6 * t * (handles[3].x - 3*handles[2].x + 3*handles[1].x - handles[0].x);


    double y = 6 * (handles[2].y - 2*handles[1].y + handles[0].y)+ 6 * t * (handles[3].y - 3*handles[2].y + 3*handles[1].y - handles[0].y);
    return {x, y};
}
    // uses the formula for curvature to find the radius of a circle at a point
    // Formula kappa(t) = (dx * ddy - dy * ddx) / (dx**2 + dy**2)**(3/2)
double curvature(double t) const {
        Point d = derivative(t);
        Point dd = secondDerivative(t);
        double num = abs(d.x * dd.y - d.y * dd.x);
        double den = pow(d.x*d.x + d.y*d.y, 1.5);
        return (den == 0) ? 0 : num / den;
    }
   


    int updatepoints(double x1, double y1,
           double x2, double y2,
           double x3, double y3,
           double x4, double y4)
    {
        handles[0] = {x1, y1};
        handles[1] = {x2, y2};
        handles[2] = {x3, y3};
        handles[3] = {x4, y4};
        Total_Arc_Length();
        return 0;
    }


    // Member function to generate the curve path
    std::vector<Point> generatePath(int resolution) const {
    std::vector<Point> path;

    if (resolution <= 0) {
        return path;
    }

    for (int i = 0; i <= resolution; i++) {
        double t = static_cast<double>(i) / resolution;

        path.push_back(GeneratePoint(t));
    }

    return path;
}

    // Uses newton rhalpson integration to get the velocities at certian points and use that to iterativy compute lenght. 
    // Needed because Beizer curves have no closed loop solution.
    // The magic Numbers are constants for part of newton rhalpson integration
    int Total_Arc_Length()  {
        static const double x[5] = { -0.9061798459, -0.5384693101, 0.0,  0.5384693101,  0.9061798459 };
        static const double w[5] = {  0.2369268851,  0.4786286705, 0.5688888889, 0.4786286705,  0.2369268851 };


        double length = 0.0;
        for (int i = 0; i < 5; i++) {
            double t = 0.5 * (x[i] + 1.0);
            Point d = derivative(t);
            double speed = sqrt(d.x * d.x + d.y * d.y);
            length += w[i] * speed;
        }
     arc_length=length*0.5;
        return 0;
    }

    // Uses newton Rhalpson Integration up to some value T by just sampling points from space above that length
    double arcLengthUpTo(double t) const {
if (t <= 0.0) return 0.0;
if (t >= 1.0) return arc_length;


static const double x_weights[5] = {-0.9061798459, -0.5384693101, 0.0, 0.5384693101, 0.9061798459};
static const double w_weights[5] = {0.2369268851, 0.4786286705, 0.5688888889, 0.4786286705, 0.2369268851};


double len = 0.0;
for (int i = 0; i < 5; i++) {
    double ti = 0.5 * t
* x_weights[i] + 0.5 * t;
    Point d = derivative(ti);
    double speed = sqrt(d.x*d.x + d.y*d.y);
    len += w_weights[i] * speed;
}
return 0.5 * t * len;


}


};

// The bezier spline is here for the spline functionality that I never got working.
class Bezier_Spline {
private:
vector<Bezier> segments;  
public:
template<typename... Segs>
Bezier_Spline(const Segs&... segs) {
        int dummy[] = { (segments.push_back(segs), 0)... };
        (void)dummy;
    }
    bool Reverse = false;


vector<Bezier> Planned_Path;
vector<pair<double,double>> Keyframes;


       






template<typename... Pairs>


void add_keyframes(const Pairs&... pairs) {
    int dummy[] = { (Keyframes.push_back(pairs), 0)... };
    (void)dummy;
}


int visualize()
{
}
};
