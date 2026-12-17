#ifndef XL7_GRAPHICS_IMPL_OPENGL_MESHES_MESH_BUFFERS_H
#define XL7_GRAPHICS_IMPL_OPENGL_MESHES_MESH_BUFFERS_H

#include "../prerequisites.h"

#include "../../../meshes/MeshBufferUsage.h"
#include "../../../meshes/DirtyRange.h"

#include <CoreLabs/byte_view.h>



// The vertex and index buffers only differ in what they hold, not in how their
// OpenGL buffer objects are created and updated, so they share these functions.



namespace xl7::graphics::impl::opengl::meshes {



    /**
     * Creates an OpenGL buffer object of the size of the given data. An immutable
     * buffer receives the data right away; any other buffer receives it with the
     * first update. Returns 0 on failure.
     */
    GLuint create_gl_mesh_buffer(graphics::meshes::MeshBufferUsage usage, cl7::byte_view data);

    /**
     * Transfers the dirty range of the given data (or all of it) to the specified
     * OpenGL buffer object, depending on the usage of the buffer.
     */
    bool update_gl_mesh_buffer(GLuint gl_buffer, graphics::meshes::MeshBufferUsage usage, const graphics::meshes::DirtyRange& dirty_range, unsigned element_stride, cl7::byte_view data);



} // namespace xl7::graphics::impl::opengl::meshes

#endif // XL7_GRAPHICS_IMPL_OPENGL_MESHES_MESH_BUFFERS_H
