
#include <cstdlib>
#include <crtdbg.h>

#include "framework.h"

#include "MyApp.h"



using namespace helloworld;



#ifdef _DEBUG
#pragma warning(disable: 4074) // Disable "initializers put in compiler reserved initialization area".
#pragma init_seg(compiler) // Global objects in this file get constructed very early on.
struct CrtDebugSetup {
    CrtDebugSetup() noexcept {
        _CrtSetDbgFlag(_CrtSetDbgFlag(_CRTDBG_REPORT_FLAG) | _CRTDBG_LEAK_CHECK_DF); // Dump leaks on process exit.
        //_crtBreakAlloc = <request_number>;
    }
} const g_crtDebugSetup;
#endif // _DEBUG



int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nShowCmd)
{
    auto app = std::make_unique<MyApp>(__argc, __wargv);
    app->run();
    return app->get_exit_code();
}
