#ifndef XL7_GRAPHICS_IMPL_OPENGL_PREREQUISITES_H
#define XL7_GRAPHICS_IMPL_OPENGL_PREREQUISITES_H

#include "./gl/types.h"
#include "./gl/constants.h"
#include "./gl/functions.h"



// The backend's own subset of the OpenGL declarations is used instead of any
// system header (such as GL/gl.h), so the two must never meet in one
// translation unit. Platform-specific context code that needs system headers
// lives in its own translation unit for that reason.



#endif // XL7_GRAPHICS_IMPL_OPENGL_PREREQUISITES_H
