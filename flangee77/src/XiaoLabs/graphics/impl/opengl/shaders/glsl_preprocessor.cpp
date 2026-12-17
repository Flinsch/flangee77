#include "glsl_preprocessor.h"

#include <CoreLabs/logging.h>
#include <CoreLabs/text/codec.h>

#include <filesystem>



namespace xl7::graphics::impl::opengl::shaders {



namespace {

    /** The version directive added if the source code does not specify any. */
    constexpr cl7::u8string_view DEFAULT_VERSION_DIRECTIVE = u8"#version 450 core";

    /** The maximum nesting depth of include files, to stop endless recursion. */
    constexpr unsigned MAX_INCLUDE_DEPTH = 32;



    bool _is_space(cl7::u8char_t c)
    {
        return c == u8' ' || c == u8'\t' || c == u8'\r';
    }

    cl7::u8string_view _trim_left(cl7::u8string_view s)
    {
        while (!s.empty() && _is_space(s.front()))
            s.remove_prefix(1);
        return s;
    }

    /**
     * Checks whether the given line is the specified preprocessor directive. If so,
     * the (left-trimmed) rest of the line is returned as argument.
     */
    bool _parse_directive(cl7::u8string_view line, cl7::u8string_view directive_name, cl7::u8string_view& argument)
    {
        line = _trim_left(line);
        if (line.empty() || line.front() != u8'#')
            return false;
        line = _trim_left(line.substr(1));

        if (!line.starts_with(directive_name))
            return false;
        line.remove_prefix(directive_name.size());
        if (!line.empty() && !_is_space(line.front()) && line.front() != u8'"' && line.front() != u8'<')
            return false;

        argument = _trim_left(line);
        return true;
    }

    /**
     * Extracts the file name of an include directive given in quotes (or angle
     * brackets). Returns an empty string if the argument is malformed.
     */
    cl7::u8string _parse_include_filename(cl7::u8string_view argument)
    {
        if (argument.empty())
            return {};

        const cl7::u8char_t closing = argument.front() == u8'<' ? u8'>' : u8'"';
        if (argument.front() != u8'"' && argument.front() != u8'<')
            return {};

        const size_t end = argument.find(closing, 1);
        if (end == cl7::u8string_view::npos || end == 1)
            return {};

        return cl7::u8string{argument.substr(1, end - 1)};
    }



    class Preprocessor
    {
    public:
        Preprocessor(const graphics::shaders::CompileOptions& compile_options, graphics::shaders::IncludeHandler* include_handler)
            : _compile_options(&compile_options)
            , _include_handler(include_handler)
        {
        }

        /**
         * Appends the given code to the output, with any include directives
         * replaced by the content of the included files. Within the main source
         * code (depth 0), the version directive is extracted, leaving an empty line
         * in its place.
         */
        bool process(cl7::u8string_view code, const cl7::u8string& directory, unsigned source_number, unsigned depth, cl7::u8string& output)
        {
            unsigned line_number = 0;

            for (size_t offset = 0; offset <= code.size(); )
            {
                size_t end = code.find(u8'\n', offset);
                if (end == cl7::u8string_view::npos)
                    end = code.size();
                cl7::u8string_view line = code.substr(offset, end - offset);
                if (!line.empty() && line.back() == u8'\r')
                    line.remove_suffix(1);
                offset = end + 1;
                ++line_number;

                cl7::u8string_view argument;

                if (depth == 0 && _version_directive.empty() && _parse_directive(line, u8"version", argument))
                {
                    _version_directive = cl7::u8string{_trim_left(line)};
                    output += u8'\n';
                    continue;
                }

                if (!_parse_directive(line, u8"include", argument))
                {
                    output += line;
                    output += u8'\n';
                    continue;
                }

                const cl7::u8string filename = _parse_include_filename(argument);
                if (filename.empty())
                {
                    LOG_ERROR(u8"Malformed include directive: " + cl7::u8string{line});
                    return false;
                }

                if (depth + 1 >= MAX_INCLUDE_DEPTH)
                {
                    LOG_ERROR(u8"\"" + filename + u8"\" exceeds the maximum include depth. Is there an include cycle?");
                    return false;
                }

                const cl7::u8string file_path = _find_include_file(directory, filename);
                if (file_path.empty())
                {
                    LOG_ERROR(u8"\"" + filename + u8"\" could not be found in any include search path.");
                    return false;
                }

                const cl7::u8string included_code = _include_handler->read_source_code(file_path);
                if (included_code.empty())
                    return false;

                const unsigned included_source_number = _next_source_number++;
                output += u8"// Source string " + cl7::text::codec::to_utf8(std::to_string(included_source_number)) + u8": " + file_path + u8"\n";
                output += u8"#line 1 " + cl7::text::codec::to_utf8(std::to_string(included_source_number)) + u8"\n";

                if (!process(included_code, _directory(file_path), included_source_number, depth + 1, output))
                    return false;

                output += u8"#line " + cl7::text::codec::to_utf8(std::to_string(line_number + 1)) + u8" " + cl7::text::codec::to_utf8(std::to_string(source_number)) + u8"\n";
            } // for each line

            return true;
        }

        /**
         * Returns the version directive extracted from the main source code, or the
         * default version directive if there was none.
         */
        cl7::u8string get_version_directive() const
        {
            if (_version_directive.empty())
                return cl7::u8string{DEFAULT_VERSION_DIRECTIVE};
            return _version_directive;
        }

    private:
        cl7::u8string _directory(const cl7::u8string& path) const
        {
            if (std::filesystem::is_directory(path))
                return path;
            return _include_handler->directory(path);
        }

        cl7::u8string _try_path(const cl7::u8string& directory, const cl7::u8string& filename) const
        {
            if (directory.empty())
                return {};

            cl7::u8string path = _directory(directory);
            if (path.empty())
                return {};

            if (path.back() != u8'\\' && path.back() != u8'/')
                path += u8'/';
            path += filename;

            return std::filesystem::is_regular_file(path) ? path : cl7::u8string{};
        }

        cl7::u8string _find_include_file(const cl7::u8string& directory, const cl7::u8string& filename) const
        {
            // 1. Try relative to the current file (or the given include path).
            cl7::u8string file_path = _try_path(directory, filename);

            // 2. Try the include directories of the compile options.
            for (const auto& include_directory : _compile_options->include_directories)
            {
                if (!file_path.empty())
                    break;
                file_path = _try_path(include_directory, filename);
            }

            // 3. Try the "global" include root of the include handler.
            if (file_path.empty())
                file_path = _try_path(_include_handler->get_include_root(), filename);

            return file_path;
        }

        const graphics::shaders::CompileOptions* _compile_options;
        graphics::shaders::IncludeHandler* _include_handler;

        cl7::u8string _version_directive;
        unsigned _next_source_number = 1;
    }; // class Preprocessor

} // namespace



    /**
     * Prepares the given GLSL source code for compilation, since GLSL itself knows
     * neither include files nor externally defined macros. The `#version` directive
     * stays the very first line (`#version 450 core` is added if there is none). It
     * is followed by the definitions of the stage macro (`XL7_VERTEX_SHADER` or
     * `XL7_PIXEL_SHADER`), of the entry point as `main`, and of the given macros.
     * Any `#include "..."` directive is replaced by the content of the file, which
     * is searched for relative to the including file (or the specified include
     * path), then in the include directories of the compile options, and finally
     * in the include root of the include handler. `#line` directives preserve the
     * line numbers in compiler messages: source string 0 is the given code, the
     * included files are numbered in the order of their inclusion.
     * Returns an empty string on failure.
     */
    cl7::u8string preprocess_glsl(cl7::u8string_view source_code, const cl7::u8string& include_path, graphics::shaders::Shader::Type shader_type, const cl7::astring& entry_point, const graphics::shaders::CompileOptions& compile_options, graphics::shaders::IncludeHandler* include_handler)
    {
        if (source_code.empty())
        {
            LOG_ERROR(u8"The given GLSL code is empty.");
            return {};
        }

        if (entry_point.empty())
        {
            LOG_ERROR(u8"No shader entry point specified.");
            return {};
        }

        assert(include_handler);

        Preprocessor preprocessor(compile_options, include_handler);

        cl7::u8string body;
        if (!preprocessor.process(source_code, include_path, 0, 0, body))
            return {};

        cl7::u8string code = preprocessor.get_version_directive() + u8"\n";

        switch (shader_type)
        {
        case graphics::shaders::Shader::Type::VertexShader:
            code += u8"#define XL7_VERTEX_SHADER 1\n";
            break;
        case graphics::shaders::Shader::Type::PixelShader:
            code += u8"#define XL7_PIXEL_SHADER 1\n";
            break;
        default:
            assert(false);
        }

        if (entry_point != "main")
            code += u8"#define " + cl7::text::codec::to_utf8(entry_point) + u8" main\n";

        for (const auto& [name, definition] : compile_options.macro_definitions)
            code += u8"#define " + cl7::text::codec::to_utf8(name) + u8" " + cl7::text::codec::to_utf8(definition) + u8"\n";

        code += u8"#line 1 0\n";
        code += body;

        return code;
    }



} // namespace xl7::graphics::impl::opengl::shaders
