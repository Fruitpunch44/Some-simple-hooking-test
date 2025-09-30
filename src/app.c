#include"app.h"

void launch_application(const char *path){
    STARTUPINFO si;
    PROCESS_INFORMATION pi;


    ZeroMemory (&si,sizeof(si));
    si.cb =sizeof(si);
    ZeroMemory(&pi,sizeof(pi));

    if(path == NULL){
        fprintf(stdout,"Empty path provided");
        fflush(stdout);
        exit(EXIT_FAILURE);
    }

    if(CreateProcess(NULL,//
    (LPSTR)path,//path to executable
    NULL,//pricess handle
    NULL,//thread handle
    FALSE,//inheritance set to false
    0,//no creation flags
    NULL,
    NULL,
    &si,//pointer to Startupinfo struct
    &pi))//pointer to process_info struct
    {
        fprintf(stdout,"have lauched the process");
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
    
}

