#ifndef MATHFUNCTIONS_H_INCLUDED
#define MATHFUNCTIONS_H_INCLUDED

// Aqui SI incluimos cabecera.h para conocer Vector3D
#include "cabecera.h"

inline double Module(Vector3D v) { return v.Module(); }
inline Vector3D Normal(Vector3D v) { return v.Normalize(); }

#endif
