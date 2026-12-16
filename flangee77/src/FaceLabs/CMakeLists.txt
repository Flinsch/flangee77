target_sources(flangee77
    PRIVATE

    fonts/Contour.cpp
    fonts/Font.cpp
    fonts/FontLoader.cpp
    fonts/Glyph.cpp
    fonts/TextLayout.cpp
    fonts/TextMetrics.cpp

    fonts/detail/ttf/RawGlyph.cpp
    fonts/detail/ttf/TrueTypeFontLoader.cpp

    fonts/raster/AbstractBitmapRasterizer.cpp
    fonts/raster/AbstractRasterizer.cpp
    fonts/raster/AnalyticalCoverageRasterizer.cpp
    fonts/raster/GlyphRasterCache.cpp
    fonts/raster/MsdfRasterizer.cpp
    fonts/raster/OversampledBitmapRasterizer.cpp
    fonts/raster/SdfRasterizer.cpp
    fonts/raster/SimpleBitmapRasterizer.cpp

    fonts/raster/detail/glyph_geometry.cpp

    fonts/render/AbstractRenderer.cpp
    fonts/render/AbstractTextureAtlasBasedRenderer.cpp
    fonts/render/BitmapRenderer.cpp
    fonts/render/Markup.cpp
    fonts/render/MsdfRenderer.cpp
    fonts/render/SdfRenderer.cpp
    fonts/render/TestRenderer.cpp

    gui/ChromeManager.cpp
    gui/Collection.cpp
    gui/Container.cpp
    gui/Face.cpp
    gui/RadioGroup.cpp
    gui/Shell.cpp
    gui/TextStyleOverlay.cpp
    gui/Theme.cpp
    gui/ThemeManager.cpp
    gui/ThemeOverlay.cpp
    gui/TrackControl.cpp

    gui/config/ChromeLoader.cpp
    gui/config/FaceBuilder.cpp
    gui/config/RadioGroupRegistry.cpp
    gui/config/StockFaceTypes.cpp
    gui/config/ThemeLoader.cpp

    gui/faces/Button.cpp
    gui/faces/CheckBox.cpp
    gui/faces/DropDown.cpp
    gui/faces/Frame.cpp
    gui/faces/Label.cpp
    gui/faces/ListBox.cpp
    gui/faces/RadioButton.cpp
    gui/faces/ScrollBar.cpp
    gui/faces/ScrollPanel.cpp
    gui/faces/Slider.cpp
    gui/faces/TextField.cpp

    gui/layout/BoxLayout.cpp
    gui/layout/DefaultLayout.cpp
    gui/layout/GridLayout.cpp
    gui/layout/Layout.cpp

    gui/render/AbstractRenderer.cpp
    gui/render/BackgroundHelper.cpp
    gui/render/CaretHelper.cpp
    gui/render/DefaultRenderer.cpp
    gui/render/ImageHelper.cpp
    gui/render/SelectionHelper.cpp
    gui/render/TextHelper.cpp
)
