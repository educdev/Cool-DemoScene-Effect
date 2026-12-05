#include <cmath>
#include <complex>
#include <math.h>
using namespace std;
typedef struct Vector3D {
  int x;
  int y;
  int z;
} Vector3D;
typedef struct Point {
  int x;
  int y;
} Point;
int size_calc(int ogsize, int z, int fov) { return (ogsize * fov) / z; }
Point project_3d(Vector3D vector3d, int fov, int wid, int hei) {
  float x = (int)(fov * ((float)vector3d.x / vector3d.z)) + wid / 2;
  float y = (int)(fov * ((float)vector3d.y / vector3d.z)) + hei / 2;
  return (Point){(int)x, (int)y};
}
Vector3D rot_X(Vector3D v, float angle) {
  float c = cosf(angle);
  float s = sinf(angle);
  float y = v.y * c - v.z * s;
  float z = v.y * s + v.z * c;
  return (Vector3D){v.x, (int)y, (int)z};
}
Vector3D rot_Y(Vector3D v, float angle) {
  float c = cosf(angle);
  float s = sinf(angle);
  float x = v.x * c + v.z * s;
  float z = -v.x * s + v.z * c;
  return (Vector3D){(int)x, v.y, (int)z};
}
Vector3D rot_Z(Vector3D v, float angle) {
  float c = cosf(angle);
  float s = sinf(angle);
  float x = v.x * c - v.y * s;
  float y = v.x * s + v.y * c;
  return (Vector3D){(int)x, (int)y, v.z};
}
int Mandelbrot_Calc(double x0, double y0, int MAX_INTERATIONS) {
  complex<double> C(x0, y0);
  complex<double> Z(0.0, 0.0);
  int interations = 0;
  while (norm(Z) <= 4.0 && interations < MAX_INTERATIONS) {
    Z = (Z * Z) + C;
    interations++;
  }
  return interations;
}