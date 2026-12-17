#include "GraphicsSystemImpl.h"

#include "./RenderingDeviceImpl.h"



namespace xl7::graphics::impl::opengl {



    // #############################################################################
    // GraphicsSystem Implementations
    // #############################################################################

    /**
     * Performs preliminary initialization steps so that the rendering device can be
     * created afterward.
     */
    bool GraphicsSystemImpl::_init_before_rendering_device_impl()
    {
        // The OpenGL context is bound to the window
        // and is therefore created with the device.
        return true;
    }

    /**
     * Handles any remaining cleanup actions after the rendering device has been
     * destroyed.
     */
    bool GraphicsSystemImpl::_shutdown_after_rendering_device_impl()
    {
        return true;
    }

    /**
     * Creates the rendering device (and all of its manager objects), but without
     * fully initializing it so that it can be initialized afterward.
     */
    RenderingDevice* GraphicsSystemImpl::_rendering_device_factory_impl()
    {
        return new RenderingDeviceImpl();
    }



} // namespace xl7::graphics::impl::opengl
