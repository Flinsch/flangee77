target_sources(flangee77-tests
    PRIVATE
    flangee77-tests.cpp


    AlgoLabs/math.cpp
    AlgoLabs/packing/Rect.cpp
    AlgoLabs/packing/AbstractRectPacker.cpp
    AlgoLabs/packing/NaiveRowPacker.cpp
    AlgoLabs/packing/MaxRectsPacker.cpp
    AlgoLabs/packing/ShelfPacker.cpp
    AlgoLabs/packing/SkylinePacker.cpp
    AlgoLabs/packing/GuillotinePacker.cpp


    CoreLabs/bits.cpp
    CoreLabs/bytes.cpp
    CoreLabs/checksum.cpp
    CoreLabs/memory.cpp
    CoreLabs/ordered_map.cpp
    CoreLabs/static_vector.cpp
    CoreLabs/utilities.cpp
    CoreLabs/Guid.cpp
    CoreLabs/Version.cpp

    CoreLabs/io/ByteReader.cpp
    CoreLabs/io/ByteWriter.cpp
    CoreLabs/io/AsciiReader.cpp
    CoreLabs/io/AsciiWriter.cpp
    CoreLabs/io/Utf8Reader.cpp
    CoreLabs/io/Utf8Writer.cpp
    CoreLabs/text/codec.cpp
    CoreLabs/text/inspect.cpp
    CoreLabs/text/transform.cpp
    CoreLabs/text/format.cpp
    CoreLabs/text/metrics.cpp


    DataLabs/Base64.cpp
    DataLabs/Buffer1d.cpp
    DataLabs/Buffer2d.cpp
    DataLabs/Buffer3d.cpp
    DataLabs/compression.cpp
    DataLabs/syntax.cpp
    DataLabs/config.cpp
    DataLabs/json.cpp
    DataLabs/yaml.cpp
    DataLabs/toml.cpp
    DataLabs/ini.cpp
    DataLabs/xml.cpp


    FaceLabs/fonts/ConfigBinding.cpp
    FaceLabs/fonts/TextLayout.cpp
    FaceLabs/fonts/raster/GlyphRasterCache.cpp
    FaceLabs/fonts/raster/scratch_inspect.cpp
    FaceLabs/fonts/render/Markup.cpp

    FaceLabs/gui/ChromeManager.cpp
    FaceLabs/gui/ConfigBinding.cpp
    FaceLabs/gui/Container.cpp
    FaceLabs/gui/Face.cpp
    FaceLabs/gui/RadioGroup.cpp
    FaceLabs/gui/Shell.cpp
    FaceLabs/gui/TextStyleOverlay.cpp
    FaceLabs/gui/Theme.cpp
    FaceLabs/gui/ThemeIntegration.cpp
    FaceLabs/gui/ThemeManager.cpp

    FaceLabs/gui/config/ChromeLoader.cpp
    FaceLabs/gui/config/FaceBuilder.cpp
    FaceLabs/gui/config/NamedRegistry.cpp
    FaceLabs/gui/config/ThemeLoader.cpp

    FaceLabs/gui/faces/Button.cpp
    FaceLabs/gui/faces/CheckBox.cpp
    FaceLabs/gui/faces/DropDown.cpp
    FaceLabs/gui/faces/Frame.cpp
    FaceLabs/gui/faces/Label.cpp
    FaceLabs/gui/faces/ListBox.cpp
    FaceLabs/gui/faces/Panel.cpp
    FaceLabs/gui/faces/PictureBox.cpp
    FaceLabs/gui/faces/RadioButton.cpp
    FaceLabs/gui/faces/ScrollBar.cpp
    FaceLabs/gui/faces/ScrollPanel.cpp
    FaceLabs/gui/faces/Slider.cpp
    FaceLabs/gui/faces/TextField.cpp
    FaceLabs/gui/layout/BoxLayout.cpp
    FaceLabs/gui/layout/DefaultLayout.cpp
    FaceLabs/gui/layout/GridLayout.cpp
    FaceLabs/gui/render/BackgroundHelper.cpp
    FaceLabs/gui/render/CaretHelper.cpp
    FaceLabs/gui/render/ImageHelper.cpp
    FaceLabs/gui/render/SelectionHelper.cpp
    FaceLabs/gui/render/TextHelper.cpp


    MathLabs/functions.cpp
    MathLabs/ops.cpp
    MathLabs/Angle.cpp
    MathLabs/ConfigBinding.cpp
    MathLabs/Vector2.cpp
    MathLabs/Vector3.cpp
    MathLabs/Vector4.cpp
    MathLabs/Matrix2x2.cpp
    MathLabs/Matrix2x3.cpp
    MathLabs/Matrix3x3.cpp
    MathLabs/Matrix3x4.cpp
    MathLabs/Matrix4x4.cpp
    MathLabs/Quaternion.cpp
    MathLabs/Line2.cpp
    MathLabs/Line3.cpp
    MathLabs/LineSegment2.cpp
    MathLabs/LineSegment3.cpp
    MathLabs/Ray2.cpp
    MathLabs/Ray3.cpp
    MathLabs/QuadraticBezier2.cpp
    MathLabs/QuadraticBezier3.cpp
    MathLabs/CubicBezier2.cpp
    MathLabs/CubicBezier3.cpp
    MathLabs/distance2.cpp
    MathLabs/distance3.cpp


    ProgLabs/ArgumentBag.cpp


    XiaoLabs/general.cpp
    XiaoLabs/Clipboard.cpp

    XiaoLabs/graphics/Color.cpp
    XiaoLabs/graphics/PixelLayout.cpp
    XiaoLabs/graphics/images/ImageProcessor.cpp
    XiaoLabs/graphics/images/ImageConverter.cpp
    XiaoLabs/graphics/images/ImageResizer.cpp
    XiaoLabs/graphics/images/codecs/netpbm/Reader.cpp
    XiaoLabs/graphics/images/codecs/netpbm/Writer.cpp
    XiaoLabs/graphics/images/codecs/png/FilterReconstructor.cpp
    XiaoLabs/graphics/images/codecs/png/PaethPredictor.cpp
    XiaoLabs/graphics/images/codecs/png/Reader.cpp
    XiaoLabs/graphics/images/codecs/png/Writer.cpp
    XiaoLabs/graphics/images/codecs/targa/codec.cpp
    XiaoLabs/graphics/images/codecs/targa/Reader.cpp
    XiaoLabs/graphics/images/codecs/targa/Writer.cpp
    XiaoLabs/graphics/meshes/ClippedQuad.cpp
    XiaoLabs/graphics/meshes/DirtyRange.cpp
    XiaoLabs/graphics/shaders/DirtyFlag.cpp
    XiaoLabs/graphics/shaders/reflection.cpp
    XiaoLabs/graphics/textures/DirtyBox.cpp
    XiaoLabs/graphics/textures/DirtyLayerBoxes.cpp
    XiaoLabs/graphics/textures/DirtyLayerRects.cpp
    XiaoLabs/graphics/textures/DirtyRect.cpp
)
