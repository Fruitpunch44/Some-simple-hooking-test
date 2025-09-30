#include "my_hook.h"
#include "app.h"


//key states
BOOL CTRL_KEY_PRESSED= FALSE;
BOOL ALT_KEY_PRESSED = FALSE;
BOOL SHIFT_KEY_PRESSED = FALSE;

//
LRESULT CALLBACK KeyboardProc(int nCode,WPARAM wParam,LPARAM lParam){
    if(nCode == HC_ACTION){
        KBDLLHOOKSTRUCT *kbp = (KBDLLHOOKSTRUCT *) lParam;
        char keynamebuffer[30];//set buffer for name
        switch (wParam) {
            case WM_KEYDOWN:
            case WM_SYSKEYDOWN:
                GetKeyNameTextA(MapVirtualKeyA(kbp->vkCode, MAPVK_VK_TO_VSC) << 16,
                                keynamebuffer, sizeof(keynamebuffer));
                printf("key %s was pressed\n", keynamebuffer);
                fflush(stdout);

                // handle various cases of which special key is pressed
                if (kbp->vkCode == VK_CONTROL || kbp->vkCode == VK_LCONTROL || kbp->vkCode == VK_RCONTROL)
                    CTRL_KEY_PRESSED = TRUE;
                if (kbp->vkCode == VK_MENU || kbp->vkCode == VK_LMENU || kbp->vkCode == VK_RMENU)
                    ALT_KEY_PRESSED = TRUE;
                if (kbp->vkCode == VK_SHIFT || kbp->vkCode == VK_LSHIFT || kbp->vkCode == VK_RSHIFT)
                    SHIFT_KEY_PRESSED = TRUE;

                // Ctrl + Shift + C //launch concerto
                if (CTRL_KEY_PRESSED && SHIFT_KEY_PRESSED && kbp->vkCode == 'C') {
                    launch_application("D:\\Concerto.exe");
                    return 1; 
                }


                 if (CTRL_KEY_PRESSED && SHIFT_KEY_PRESSED && kbp->vkCode == 'B') {
                    launch_application("E:\\SteamLibrary\\steamapps\\common\\BlazBlue Centralfiction\\BBCF.exe");
                    return 1; 
                }
            
                 if (CTRL_KEY_PRESSED && kbp->vkCode == 'E') {
                    exit(EXIT_SUCCESS);
                    return 1; 
                }
                break;

            case WM_KEYUP:
            case WM_SYSKEYUP:
                GetKeyNameTextA(MapVirtualKeyA(kbp->vkCode, MAPVK_VK_TO_VSC) << 16,
                                keynamebuffer, sizeof(keynamebuffer));
                printf("key %s was released\n", keynamebuffer);
                fflush(stdout);

                if (kbp->vkCode == VK_CONTROL || kbp->vkCode == VK_LCONTROL || kbp->vkCode == VK_RCONTROL)
                    CTRL_KEY_PRESSED = FALSE;
                if (kbp->vkCode == VK_MENU || kbp->vkCode == VK_LMENU || kbp->vkCode == VK_RMENU)
                    ALT_KEY_PRESSED = FALSE;
                if (kbp->vkCode == VK_SHIFT || kbp->vkCode == VK_LSHIFT || kbp->vkCode == VK_RSHIFT)
                    SHIFT_KEY_PRESSED = FALSE;
                break;

            default:
                return CallNextHookEx(NULL, nCode, wParam, lParam);
        }
    }
    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

int main(){
    //set hook instance
    HINSTANCE instance = GetModuleHandle(NULL);
    HHOOK test2= SetWindowsHookEx(WH_KEYBOARD_LL,KeyboardProc,instance,0);

    if(!test2){
        printf("an error occured %d ",GetLastError());
        exit(EXIT_FAILURE);
    }
    MSG msg;
    while(GetMessage(&msg,NULL,0,0)){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    UnhookWindowsHookEx(test2);
    return 0;
}