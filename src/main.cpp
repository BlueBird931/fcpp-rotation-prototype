#include "lib/data/matrix.hpp"
#include "lib/data/triple.hpp"
#include "lib/body.hpp"
#include <iomanip>
#include <cmath>

using namespace std;

/**
 * @brief returns the inertia tensor for a spherical body
 * @param mass the mass of the body
 * @param radius radius of the spherical body
 */
matrix get_spherical_I(double mass, double radius) {
    matrix I(3, 3, 0.0);
    double inertia = (2.0 / 5.0) * mass * (radius * radius); //I = 2/5mr^2
    I(0,0) = inertia;
    I(1,1) = inertia;
    I(2,2) = inertia;
    return I;
}

/**
 * @brief returns the inertia tensor for a parallelepiped body
 */
matrix get_box_I(double mass, double width, double height, double depth) {
    matrix I(3, 3, 0.0);
    I(0,0) = (mass / 12.0) * (height*height + depth*depth);   // Ixx
    I(1,1) = (mass / 12.0) * (width*width + depth*depth);    // Iyy  
    I(2,2) = (mass / 12.0) * (width*width + height*height);  // Izz
    return I;
}

// Debug print functions:
void print_test_header(const string& test_name) {
    cout << "\n" << string(50, '=') << endl;
    cout << "TEST: " << test_name << endl;
    cout << string(50, '=') << endl;
}

void print_body_state(const body& b, int step, double time) {
    cout << fixed << setprecision(4);
    cout << "Step " << setw(3) << step << " (t=" << setw(6) << time << "s): " << b;
}

void print_force(const triple& force, const triple& point) {
    cout << fixed << setprecision(4);
    cout << "Applying force f(" << force(0) << ", " << force(1) << ", " << force(2)<< ") - at point: p(" << point(0) << ", " << point(1) << ", " << point(2)<< ")\n";
}

// Test functions:

/**
 * @brief test with no forces applied
 */
void test_no_force_stability() {
    print_test_header("No Forces");
    
    body sphere = body(5.0, get_spherical_I(5.0, 1.0));
    double dt = 1.0/60.0;
    
    for(int i = 1; i <= 50; i++) {
        sphere.clear_forces();
        sphere.integrate(dt);
        print_body_state(sphere, i, i * dt);
    }
}

/**
 * @brief test one initial impulse applied
 */
void test_initial_force() {
    print_test_header("Initial force applied");
    
    body sphere = body(5.0, get_spherical_I(5.0, 1.0));
    double dt = 1.0/60.0;

    sphere.clear_forces();
    sphere.apply_force_at_point(triple(0.0, 0.0, 100.0), triple(10.0, 0.0, 0.0));
    sphere.integrate(dt);
    print_body_state(sphere, 0, 0 * dt);

    sphere.clear_forces();

    for(int i = 1; i <= 100; i++) {
        sphere.integrate(dt);
        print_body_state(sphere, i, i * dt);
    }
}

/**
 * @brief test with an initial impulse and a second one on a different axis after 50 integration steps
 */
void test_mixed_forces() {
    print_test_header("Mixed forces applied");
    
    body sphere = body(5.0, get_spherical_I(5.0, 1.0));
    double dt = 1.0/60.0;
    
    // first impulse of f(0, 0, 100) on p(0, 10, 0)
    triple force = triple(0.0, 0.0, 100.0);
    triple point = triple(0.0, 10.0, 0.0);

    sphere.clear_forces();
    sphere.apply_force_at_point(force, point);
    sphere.integrate(dt);
    print_body_state(sphere, 0, 0 * dt);

    sphere.clear_forces();
    
    for(int i = 1; i < 50; i++) { 
        sphere.integrate(dt);
        print_body_state(sphere, i, i * dt);
    }

    // second impulse of f(100, 0, 0) on p(0, 10, 0) 
    force = triple(100.0, 0.0, 0.0);

    sphere.apply_force_at_point(force, point);
    sphere.integrate(dt);
    print_body_state(sphere, 50, 50 * dt);

    sphere.clear_forces();

    for(int i = 1; i <= 50; i++) {
        sphere.integrate(dt);
        print_body_state(sphere, i + 50, (i + 50) * dt);
    }
}


int main() {
    cout << "Rigid body rotation simulation testing" << endl;
    cout << "======================================" << endl;
    
    try {
        //test_initial_force();
        test_mixed_forces();
        
        cout << "\n" << string(50, '=') << endl;
        cout << "ALL TESTS COMPLETED" << endl;
        cout << string(50, '=') << endl;
        
    } catch(const exception& e) {
        cout << "\nERROR: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}