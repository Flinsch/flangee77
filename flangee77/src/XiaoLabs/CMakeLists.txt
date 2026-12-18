target_sources(flangee77
    PRIVATE
    Clipboard.cpp
    Config.cpp
    ConfigProvider.cpp
    DriverResolver.cpp
    MainWindow.cpp

    detail/windows/ClipboardImpl.cpp
    detail/windows/WindowImpl.cpp

    graphics/ChannelOrder.cpp
    graphics/Color.cpp
    graphics/GraphicsSystem.cpp
    graphics/PixelFormat.cpp
    graphics/PixelLayout.cpp
    graphics/QuadRenderer.cpp
    graphics/RenderingContext.cpp
    graphics/RenderingDevice.cpp

    graphics/images/Image.cpp
    graphics/images/ImageArray.cpp
    graphics/images/ImageAtlas.cpp
    graphics/images/ImageConverter.cpp
    graphics/images/ImageDesc.cpp
    graphics/images/ImageReader.cpp
    graphics/images/ImageProcessor.cpp
    graphics/images/ImageResizer.cpp
    graphics/images/ImageWriter.cpp
    graphics/images/codecs/netpbm/Reader.cpp
    graphics/images/codecs/netpbm/Writer.cpp
    graphics/images/codecs/png/ChunkReader.cpp
    graphics/images/codecs/png/ChunkWriter.cpp
    graphics/images/codecs/png/FilterEncoder.cpp
    graphics/images/codecs/png/FilterReconstructor.cpp
    graphics/images/codecs/png/PaethPredictor.cpp
    graphics/images/codecs/png/Reader.cpp
    graphics/images/codecs/png/Writer.cpp
    graphics/images/codecs/targa/Reader.cpp
    graphics/images/codecs/targa/RleDecoder.cpp
    graphics/images/codecs/targa/RleEncoder.cpp
    graphics/images/codecs/targa/Writer.cpp

    graphics/meshes/ClippedQuad.cpp
    graphics/meshes/IndexBuffer.cpp
    graphics/meshes/IndexBufferUpdater.cpp
    graphics/meshes/MeshBuffer.cpp
    graphics/meshes/MeshBufferUpdater.cpp
    graphics/meshes/MeshManager.cpp
    graphics/meshes/MeshUtil.cpp
    graphics/meshes/VertexBuffer.cpp
    graphics/meshes/VertexBufferUpdater.cpp
    graphics/meshes/VertexLayout.cpp

    graphics/shaders/ConstantBuffer.cpp
    graphics/shaders/ConstantBufferLayout.cpp
    graphics/shaders/ConstantBufferMapping.cpp
    graphics/shaders/ConstantBufferUpdater.cpp
    graphics/shaders/FileIncludeHandler.cpp
    graphics/shaders/IncludeHandler.cpp
    graphics/shaders/PixelShader.cpp
    graphics/shaders/Shader.cpp
    graphics/shaders/ShaderCode.cpp
    graphics/shaders/ShaderCompiler.cpp
    graphics/shaders/ShaderManager.cpp
    graphics/shaders/VertexShader.cpp

    graphics/states/BlendState.cpp
    graphics/states/DepthStencilState.cpp
    graphics/states/RasterizerState.cpp
    graphics/states/SamplerState.cpp
    graphics/states/StateManager.cpp

    graphics/surfaces/DepthStencilSurface.cpp
    graphics/surfaces/FramebufferSurface.cpp
    graphics/surfaces/RenderTargetSurface.cpp
    graphics/surfaces/Surface.cpp
    graphics/surfaces/SurfaceManager.cpp

    graphics/textures/Cubemap.cpp
    graphics/textures/CubemapUpdater.cpp
    graphics/textures/Texture.cpp
    graphics/textures/Texture2D.cpp
    graphics/textures/Texture2DArray.cpp
    graphics/textures/Texture2DArrayUpdater.cpp
    graphics/textures/Texture2DUpdater.cpp
    graphics/textures/Texture3D.cpp
    graphics/textures/Texture3DUpdater.cpp
    graphics/textures/TextureManager.cpp
    graphics/textures/TextureUpdater.cpp

    input/AnalogState.cpp
    input/DigitalState.cpp
    input/GameController.cpp
    input/GameControllerSystem.cpp
    input/Keyboard.cpp
    input/KeyboardMouseSystem.cpp
    input/Mouse.cpp

    resources/AbstractResourceUpdater.cpp
    resources/Resource.cpp
    resources/ResourceManager.cpp
)

target_sources(flangee77
    PRIVATE
    graphics/impl/shared/errors.cpp

    graphics/impl/shared/meshes/ComposedVertexLayout.cpp
    graphics/impl/shared/meshes/MeshBufferDiscardPolicy.cpp
    graphics/impl/shared/meshes/VertexBufferBinding.cpp
)



# #############################################################################
# Backends
# #############################################################################

# Which backends are compiled in is decided here, based on the environment and
# on optional explicit deactivation (e.g., -DXL7_GRAPHICS_DIRECT3D11=OFF). Which
# of the compiled-in backends is actually used is still decided at runtime by
# the configuration (e.g., the video driver name).
#
# Each backend gets a cache option (e.g., XL7_GRAPHICS_DIRECT3D11) that defaults
# to whether the environment supports it, and a public compile definition that
# is always set to 0 or 1 (e.g., XL7_GRAPHICS_IMPL_DIRECT3D11_ENABLED). Any
# future component (audio, for instance) declares its backends the same way.

# Declares a backend option and its compile definition. The remaining arguments
# form the condition under which the environment supports the backend.
function(xl7_declare_backend option_name component label)
    if(${ARGN})
        set(available ON)
    else()
        set(available OFF)
    endif()

    option(${option_name} "Compile in the ${label} backend (${component})." ${available})

    # Since the default already reflects availability, an enabled but
    # unavailable backend can only have been requested explicitly.
    if(${option_name} AND NOT available)
        message(FATAL_ERROR "${option_name} is ON, but the ${label} backend (${component}) is not available for this platform/compiler.")
    endif()

    string(REGEX REPLACE "^XL7_([A-Z0-9]+)_(.+)$" "XL7_\\1_IMPL_\\2_ENABLED" macro_name ${option_name})
    string(MAKE_C_IDENTIFIER "XL7_BACKENDS_${component}" property_name)
    if(${option_name})
        target_compile_definitions(flangee77 PUBLIC ${macro_name}=1)
        set_property(GLOBAL APPEND PROPERTY ${property_name} "${label}")
    else()
        target_compile_definitions(flangee77 PUBLIC ${macro_name}=0)
    endif()
endfunction()

# Reports the compiled-in backends of a component, warning if there are none.
function(xl7_report_backends component)
    string(MAKE_C_IDENTIFIER "XL7_BACKENDS_${component}" property_name)
    get_property(labels GLOBAL PROPERTY ${property_name})
    if(labels)
        list(JOIN labels ", " labels)
        message(STATUS "XiaoLabs ${component} backends: ${labels}")
    else()
        message(WARNING "No XiaoLabs ${component} backend is compiled in: an application will fail to initialize.")
    endif()
endfunction()



xl7_declare_backend(XL7_GRAPHICS_DIRECT3D11 "graphics" "Direct3D 11" WIN32 AND MSVC)
xl7_declare_backend(XL7_GRAPHICS_DIRECT3D9 "graphics" "Direct3D 9" WIN32)
xl7_declare_backend(XL7_GRAPHICS_OPENGL "graphics" "OpenGL" WIN32)
xl7_declare_backend(XL7_INPUT_RAWINPUT "keyboard/mouse input" "Raw Input" WIN32)
xl7_declare_backend(XL7_INPUT_XINPUT "game controller input" "XInput" WIN32)

xl7_report_backends("graphics")
xl7_report_backends("keyboard/mouse input")
xl7_report_backends("game controller input")



if(XL7_GRAPHICS_DIRECT3D11 OR XL7_GRAPHICS_DIRECT3D9)
    target_sources(flangee77
        PRIVATE
        graphics/impl/shared/shaders/D3DShaderCompiler.cpp
    )

    target_link_libraries(flangee77
        PUBLIC
        dxgi
        d3dcompiler
    )
endif()

if(XL7_GRAPHICS_DIRECT3D9)
    target_sources(flangee77
        PRIVATE
        graphics/impl/direct3d9/errors.cpp
        graphics/impl/direct3d9/GraphicsSystemImpl.cpp
        graphics/impl/direct3d9/mappings.cpp
        graphics/impl/direct3d9/RenderingContextImpl.cpp
        graphics/impl/direct3d9/RenderingDeviceImpl.cpp
        graphics/impl/direct3d9/ResourceFactoryImpl.cpp

        graphics/impl/direct3d9/meshes/IndexBufferImpl.cpp
        graphics/impl/direct3d9/meshes/VertexBufferImpl.cpp

        graphics/impl/direct3d9/shaders/ConstantBufferImpl.cpp
        graphics/impl/direct3d9/shaders/D3DShaderReflection.cpp
        graphics/impl/direct3d9/shaders/PixelShaderImpl.cpp
        graphics/impl/direct3d9/shaders/VertexShaderImpl.cpp

        graphics/impl/direct3d9/states/BlendStateImpl.cpp
        graphics/impl/direct3d9/states/DepthStencilStateImpl.cpp
        graphics/impl/direct3d9/states/RasterizerStateImpl.cpp
        graphics/impl/direct3d9/states/SamplerStateImpl.cpp

        #graphics/impl/direct3d9/surfaces/

        graphics/impl/direct3d9/textures/Texture2DImpl.cpp
    )

    target_link_libraries(flangee77
        PUBLIC
        d3d9
    )
endif()

if(XL7_GRAPHICS_DIRECT3D11)
    target_sources(flangee77
        PRIVATE
        graphics/impl/direct3d11/errors.cpp
        graphics/impl/direct3d11/GraphicsSystemImpl.cpp
        graphics/impl/direct3d11/mappings.cpp
        graphics/impl/direct3d11/RenderingContextImpl.cpp
        graphics/impl/direct3d11/RenderingDeviceImpl.cpp
        graphics/impl/direct3d11/ResourceFactoryImpl.cpp

        graphics/impl/direct3d11/meshes/IndexBufferImpl.cpp
        graphics/impl/direct3d11/meshes/input_layouts.cpp
        graphics/impl/direct3d11/meshes/VertexBufferImpl.cpp

        graphics/impl/direct3d11/shaders/ConstantBufferImpl.cpp
        graphics/impl/direct3d11/shaders/D3DConstantBufferWrapper.cpp
        graphics/impl/direct3d11/shaders/D3DShaderReflection.cpp
        graphics/impl/direct3d11/shaders/PixelShaderImpl.cpp
        graphics/impl/direct3d11/shaders/VertexShaderImpl.cpp

        graphics/impl/direct3d11/states/BlendStateImpl.cpp
        graphics/impl/direct3d11/states/DepthStencilStateImpl.cpp
        graphics/impl/direct3d11/states/RasterizerStateImpl.cpp
        graphics/impl/direct3d11/states/SamplerStateImpl.cpp

        #graphics/impl/direct3d11/surfaces/

        graphics/impl/direct3d11/textures/Texture2DImpl.cpp
    )

    target_link_libraries(flangee77
        PUBLIC
        d3d11
        dxguid
    )
endif()

if(XL7_GRAPHICS_OPENGL)
    target_sources(flangee77
        PRIVATE
        graphics/impl/opengl/errors.cpp
        graphics/impl/opengl/GraphicsSystemImpl.cpp
        graphics/impl/opengl/mappings.cpp
        graphics/impl/opengl/RenderingContextImpl.cpp
        graphics/impl/opengl/RenderingDeviceImpl.cpp
        graphics/impl/opengl/ResourceFactoryImpl.cpp

        graphics/impl/opengl/gl/functions.cpp

        graphics/impl/opengl/meshes/IndexBufferImpl.cpp
        graphics/impl/opengl/meshes/mesh_buffers.cpp
        graphics/impl/opengl/meshes/vertex_arrays.cpp
        graphics/impl/opengl/meshes/VertexBufferImpl.cpp

        graphics/impl/opengl/shaders/ConstantBufferImpl.cpp
        graphics/impl/opengl/shaders/glsl_preprocessor.cpp
        graphics/impl/opengl/shaders/PixelShaderImpl.cpp
        graphics/impl/opengl/shaders/shader_programs.cpp
        graphics/impl/opengl/shaders/UniformBufferWrapper.cpp
        graphics/impl/opengl/shaders/VertexShaderImpl.cpp

        graphics/impl/opengl/states/BlendStateImpl.cpp
        graphics/impl/opengl/states/DepthStencilStateImpl.cpp
        graphics/impl/opengl/states/RasterizerStateImpl.cpp
        graphics/impl/opengl/states/SamplerStateImpl.cpp

        graphics/impl/opengl/textures/Texture2DImpl.cpp
    )

    if(WIN32)
        target_sources(flangee77
            PRIVATE
            graphics/impl/opengl/platform/windows/ContextImpl.cpp
        )

        target_link_libraries(flangee77
            PUBLIC
            opengl32
        )
    endif()
endif()

if(XL7_INPUT_RAWINPUT)
    target_sources(flangee77
        PRIVATE
        input/impl/rawinput/KeyboardMouseSystemImpl.cpp
    )
endif()

if(XL7_INPUT_XINPUT)
    target_sources(flangee77
        PRIVATE
        input/impl/xinput/GameControllerSystemImpl.cpp
    )

    target_link_libraries(flangee77
        PUBLIC
        Xinput9_1_0
    )
endif()
