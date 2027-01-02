#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <CommCtrl.h>

#define ISO_SECTOR_SIZE 2048
#define DISCARDED_ENDING_BYTES 288
#define DISCARDED_HEADER_BYTES 16
#define ID_BROWSE_CUE 101
#define ID_BROWSE_BIN 102
#define ID_BROWSE_OP 103
#define ID_CONVERT 104

// function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void browse_functionality(HWND, HWND, char*);
void save_functionality(HWND, HWND);
int iTakeUserInput(char*, char*);
int iOnClickConvertButton(char*, HWND, HWND);



// global variables
FILE *fp_cue = NULL;
FILE *fp_bin = NULL;
FILE *fp_op = NULL;

// char* path_cue;
// char* path_bin;

// function declarations
int uninitialise(void);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpszCmdLine);

    // variable declarations
	WNDCLASSEX wndclass;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("BISOC - Bin To ISO Converter");

    // code
	// INitialization of WNDCLASSEX structure
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW;
	wndclass.cbClsExtra = 0;
	wndclass.cbWndExtra = 0;
	wndclass.lpfnWndProc = WndProc;
	
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	wndclass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
	wndclass.lpszClassName = szAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(NULL, IDI_APPLICATION);
	//wndclass.

	// Registering above wndclassex
	RegisterClassEx(&wndclass);

	// Create the window
	hwnd = CreateWindow(szAppName,
						TEXT("BISOC"),
						WS_OVERLAPPEDWINDOW,
						CW_USEDEFAULT,
						CW_USEDEFAULT,
						CW_USEDEFAULT,
						CW_USEDEFAULT,
						NULL,
						NULL,
						hInstance,
						NULL);

    // Show Window
	ShowWindow(hwnd, iCmdShow);

	// Update the Window
	UpdateWindow(hwnd);

	// Message Loop
	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

    // cleanup
    uninitialise();

    // return 0;
    return (int)msg.wParam;
}

// Callback function
LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    static HWND cue_tb_hwnd,cue_tf_hwnd, intro_hwnd, cue_browse_button_hwnd;
    static HWND bin_tb_hwnd,bin_tf_hwnd, bin_browse_button_hwnd;
    static HWND op_tb_hwnd,op_tf_hwnd, op_browse_button_hwnd;
    static HWND convert_button_hwnd, progress_bar_hwnd;

    // code
    switch(iMsg)
    {
        case WM_CREATE:
            // MessageBox(hwnd, TEXT("This is WM_CREATE"), TEXT("Message"), MB_OK);
            intro_hwnd = CreateWindow(TEXT("STATIC"),
						TEXT("BIN to ISO converter by Karan\nPlease start by selecting your BIN and CUE files below:\n"),
						WS_CHILD | WS_VISIBLE,
						20, 20,
						400, 250,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            cue_tb_hwnd = CreateWindow(TEXT("STATIC"),
						TEXT("CUE file:"),
						WS_CHILD | WS_VISIBLE,
						20, 60,
						80, 25,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            cue_tf_hwnd = CreateWindow(TEXT("EDIT"),
						TEXT(""),
						WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
						100, 60,
						400, 25,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            cue_browse_button_hwnd = CreateWindow(TEXT("BUTTON"),
						TEXT("Browse"),
						WS_CHILD | WS_VISIBLE | WS_BORDER,
						500, 60,
						100, 20,
						hwnd,
						(HMENU)ID_BROWSE_CUE,
						GetModuleHandle(NULL),
						NULL);
            bin_tb_hwnd = CreateWindow(TEXT("STATIC"),
						TEXT("BIN file:"),
						WS_CHILD | WS_VISIBLE,
						20, 100,
						80, 25,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            bin_tf_hwnd = CreateWindow(TEXT("EDIT"),
						TEXT(""),
						WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
						100, 100,
						400, 25,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            bin_browse_button_hwnd = CreateWindow(TEXT("BUTTON"),
						TEXT("Browse"),
						WS_CHILD | WS_VISIBLE | WS_BORDER,
						500, 100,
						100, 20,
						hwnd,
						(HMENU)ID_BROWSE_BIN,
						GetModuleHandle(NULL),
						NULL);
             op_tb_hwnd = CreateWindow(TEXT("STATIC"),
						TEXT("Output Path:"),
						WS_CHILD | WS_VISIBLE,
						20, 160,
						80, 25,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            op_tf_hwnd = CreateWindow(TEXT("EDIT"),
						TEXT(""),
						WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL,
						100, 160,
						400, 25,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            op_browse_button_hwnd = CreateWindow(TEXT("BUTTON"),
						TEXT("Browse"),
						WS_CHILD | WS_VISIBLE | WS_BORDER,
						500, 160,
						100, 20,
						hwnd,
						(HMENU)ID_BROWSE_OP,
						GetModuleHandle(NULL),
						NULL);
            convert_button_hwnd = CreateWindow(TEXT("BUTTON"),
						TEXT("Convert"),
						WS_CHILD | WS_VISIBLE | WS_BORDER,
						100, 200,
						100, 20,
						hwnd,
						(HMENU)ID_CONVERT,
						GetModuleHandle(NULL),
						NULL);
            progress_bar_hwnd = CreateWindow(PROGRESS_CLASS,
						TEXT(""),
						WS_CHILD | WS_VISIBLE | WS_BORDER,
						100, 600,
						500, 20,
						hwnd,
						NULL,
						GetModuleHandle(NULL),
						NULL);
            SendMessage(progress_bar_hwnd, PBM_SETRANGE32, 0, 100);
            // SendMessage(progress_bar_hwnd, PBM_SETPOS, 50, 0);
            break;
        case WM_COMMAND:
            // TCHAR msg[256];
            TCHAR bin_path[MAX_PATH] = {0};
            TCHAR cue_path[MAX_PATH] = {0};
            TCHAR op_path[MAX_PATH] = {0};
            if (wParam == ID_BROWSE_CUE)
                browse_functionality(hwnd, cue_tf_hwnd, TEXT("All Files\0*.cue\0"));
            else if (wParam == ID_BROWSE_BIN)
                browse_functionality(hwnd, bin_tf_hwnd, TEXT("All FIles\0*.bin\0"));
            else if (wParam == ID_BROWSE_OP)
                save_functionality(hwnd, op_tf_hwnd);
            else if (wParam == ID_CONVERT)
            {
                GetWindowText(bin_tf_hwnd, bin_path, MAX_PATH);
                GetWindowText(cue_tf_hwnd, cue_path, MAX_PATH);
                GetWindowText(op_tf_hwnd, op_path, MAX_PATH);
                // MessageBox(hwnd, bin_path, TEXT("Message"), MB_OK); 
                // MessageBox(hwnd, cue_path, TEXT("Message"), MB_OK);
                MessageBox(hwnd, op_path, TEXT("Message"), MB_OK);

                if (strcmp(op_path,cue_path) == 0)
                {
                    MessageBox(hwnd, TEXT("Both CUE and output files have the same paths! Aborting"), TEXT("Message"), MB_OK);
                    uninitialise();
                    return -1;
                }

                if (strcmp(op_path,bin_path) == 0)
                {
                    MessageBox(hwnd, TEXT("Both BIN and output files have the same paths! Aborting"), TEXT("Message"), MB_OK);
                    uninitialise();
                    return -1;
                }

                if (strcmp(bin_path,cue_path) == 0)
                {
                    MessageBox(hwnd, TEXT("Both CUE and BIN files have the same paths! Aborting"), TEXT("Message"), MB_OK);
                    uninitialise();
                    return -1;
                }

                if (iTakeUserInput(cue_path, bin_path) == 0)
                {
                    int res = iOnClickConvertButton(op_path, progress_bar_hwnd, hwnd);
                    if (res == 0)
                    {
                        MessageBox(hwnd, TEXT("Conversion Complete"), TEXT("Message"), MB_OK);
                    }
                    else
                    {
                        MessageBox(hwnd, TEXT("Conversion Failed"), TEXT("Message"), MB_OK);
                    }
                }
            }
            break;
        case WM_KEYDOWN:
            // MessageBox(hwnd, TEXT("This is WM_KEYDOWN"), TEXT("Message"), MB_OK);
            break;
        case WM_LBUTTONDOWN:
            // MessageBox(hwnd, TEXT("This is WM_LBUTTONDOWN"), TEXT("Message"), MB_OK);
            break;
        case WM_RBUTTONDOWN:
            // MessageBox(hwnd, TEXT("This is WM_RBUTTONDOWN"), TEXT("Message"), MB_OK);
            break;
        case WM_PAINT:
            // GetClientRect(hwnd, &rc);
            // hdc = BeginPaint(hwnd, &ps);
            // // const char text[] = str;
            // TextOutA(hdc, 5, 5, text, sizeof(text) - 1);

            // EndPaint(hwnd, &ps);
		    break;
        case WM_DESTROY:
            MessageBox(hwnd, TEXT("Thank you for using this software!"), TEXT("Message"), MB_OK);
            PostQuitMessage(0);
            break;
        default:
            break;
    }

    return DefWindowProc(hwnd, iMsg, wParam, lParam);
}

int uninitialise()
{
    if (fp_op)
    {
        fclose (fp_op);

        fp_op = NULL;
    }
    if (fp_cue)
    {
        fclose(fp_cue);

        fp_cue = NULL;
    }

    if (fp_bin)
    {
        fclose(fp_bin);

        fp_bin = NULL;
    }

    return 0;
}

int iTakeUserInput(char* path_cue, char* path_bin)
{
    if (path_cue == NULL)
    {
        printf("CUE file could not be read\n");
        uninitialise();
        return -1;
    }

    if (path_bin == NULL)
    {
        printf("BIN file could not be read\n");
        uninitialise();
        return -1;
    }
    
    errno_t cue_err = fopen_s(&fp_cue, path_cue, "r");
    errno_t bin_err = fopen_s(&fp_bin, path_bin, "rb");

    if(cue_err)
    {
        printf("Error reading CUE file\n");
        uninitialise();
        return 1;
    }

    if(bin_err)
    {
        printf("Error reading BIN file\n");
        uninitialise();
        return 1;
    }

    return 0;
}

int iOnClickConvertButton(char* path_op, HWND bar_hwnd, HWND hwnd)
{
    static int track_num = 0;
    static char mode[6];
    static int sector_size = 0;

    static char* tokens = NULL;
    // char* sub_tok = NULL;
    static char* next = NULL;
    // char* sub_next = NULL;

    char line [300];

    for (int j = 0; j < 5; j++)
    {
        mode[j] = 'a'; // giving mode a default value
    }

    mode[5] = '\0';

    printf("Reading contents of the CUE file...\n\n");
    while (fgets(line, sizeof(line), fp_cue) != NULL) 
    {
        printf("%s\n", line);

        if (strstr(line, "TRACK"))
        {
            tokens = strtok_s(line, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                uninitialise();
                return 1;
            }

            tokens = strtok_s(NULL, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                uninitialise();
                return 1;
            }


            track_num = atoi(tokens);

            tokens = strtok_s(NULL, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                uninitialise();
                return 1;
            }

            strcpy_s(mode,6,tokens);

            tokens = strtok_s(NULL, "/ ", &next);

            if (tokens == NULL)
            {
                printf("CUE file contents could not be read\n");
                uninitialise();
                return 1;
            }

            sector_size = atoi(tokens);
        }

    }

    printf("track_num: %d\nmode: %s\nsector_size: %d\n", track_num, mode, sector_size);

    if (strcmp(mode,"MODE1") != 0 || sector_size != 2352)
    {
        printf("Unsupported or corrupted file detected\n");
        uninitialise();
        return -1;
    }

    if (sector_size == 0)
    {
        printf("Unsupported or corrupted file detected\n");
        uninitialise();
        return -1;
    }

    printf("Finding size of the BIN file...\n\n");
    fseek(fp_bin, 0, SEEK_END);

    long bin_size = ftell(fp_bin);

    if (bin_size == 0)
    {
        printf("Binary has a size of 0!\n");
        uninitialise();
        return -1;
    }

    // return cursor to beginningof bin file
    fseek(fp_bin, 0, SEEK_SET);

    printf("BIN file size: %ld\n", bin_size);

    // check if BIN file size is divisiible by 2352

    if (bin_size % sector_size == 0)
    {
        printf("BIN size is divisible by %d!: %ld\n\n", sector_size,bin_size/sector_size);
    }
    else
    {
        printf("BIN size not divisible by %d, something is wrong\n", sector_size);
        uninitialise();
        return -1;  
    }

    // read first sector

    unsigned char buffer[2352];

    // create output file

    errno_t op_err = fopen_s(&fp_op, path_op, "wb");

    if(op_err)
    {
        printf("Error creating output ISO file\n");
        uninitialise();
        return 1;
    }
    else
    {
        printf("output file created\n");
    }

    printf("Writing output iso file...");


    for (int j = 0; j < bin_size/sector_size; j++)
    {
        int progress_percentage = (100*j) / (bin_size/sector_size);
        SendMessage(bar_hwnd, PBM_SETPOS, progress_percentage, 0);

        fseek(fp_bin, DISCARDED_HEADER_BYTES, SEEK_CUR); // start from 16th byte, ignore 16 byte header

        int sec_byte_count = fread(buffer, 1, ISO_SECTOR_SIZE, fp_bin); // read 2048 bytes, ignore last 2352-20488 bytes

        if (sec_byte_count != ISO_SECTOR_SIZE)
        {
            printf("Incorrect sector byte count\n");
            uninitialise();
            return -1;
        }

        int bytes_written = fwrite(buffer, 1,ISO_SECTOR_SIZE,fp_op);

        if (bytes_written != ISO_SECTOR_SIZE)
        {
            printf("Incorrect number of bytes written,aborting...\n");
            uninitialise();
            return -1;
        }

        fseek(fp_bin, DISCARDED_ENDING_BYTES, SEEK_CUR); // skip 288 bytes and move to the next sector
    }

    // printf("Done!\n");

    fclose (fp_op);

    fp_op = NULL;

    // printf("Verifying output file...\n");
    MessageBox(hwnd, TEXT("Verifying output file...\n"), TEXT("MEssage"), MB_OK);

    op_err = fopen_s(&fp_op, path_op, "rb");

    if(op_err)
    {
        printf("Error opening output ISO file\n");
        // MessageBox(hwnd, TEXT("Verifying output file...\n"), TEXT("MEssage"), MB_OK);
        uninitialise();
        return 1;
    }
    else
    {
        printf("output file opened\n");
        // MessageBox(hwnd, TEXT("Verifying output file...\n"), TEXT("MEssage"), MB_OK);
    }


    fseek(fp_op, 16*ISO_SECTOR_SIZE+1, SEEK_SET);

    unsigned char buff[5];

    fread(buff, 1, 5, fp_op);

    // printf("%s\n", buff);

    int res = memcmp(buff, "CD001", 5);

    if (res != 0)
    {
        printf("File verification failed\n");
        // MessageBox(hwnd, TEXT("Verifying output file...\n"), TEXT("MEssage"), MB_OK);
        uninitialise();
        return -1;
    }
    else
    {
        printf("File verified succesfully\n");
        // MessageBox(hwnd, TEXT("Verifying output file...\n"), TEXT("MEssage"), MB_OK);
    }

    return 0;
}

void browse_functionality(HWND hwnd, HWND displ_hwnd, char* displ_str)
{
    // MessageBox(hwnd, TEXT("test"), TEXT("MEssage"), MB_OK);
    TCHAR address[MAX_PATH] = {0};
    // int OpenFileName = {0};
    OPENFILENAME opfn = {0};
    opfn.lStructSize = sizeof(opfn);
    opfn.hwndOwner = hwnd;
    opfn.lpstrFilter = displ_str;
    opfn.lpstrFile = address;
    opfn.nMaxFile = MAX_PATH;
    opfn.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

    int res = GetOpenFileName(&opfn);

    if (res != 0)
    {
        LPCSTR text = address;
        SetWindowText(displ_hwnd, text);

    }
    // printf("%d\n", res);
    // MessageBox(hwnd, address, TEXT("Message"), MB_OK);
    // wsprintf(msg, TEXT("result: %d, error: 0x%lX"), res, CommDlgExtendedError());
    // MessageBox(hwnd, msg, TEXT("Debug"), MB_OK);
}

void save_functionality(HWND hwnd, HWND displ_hwnd)
{
    // MessageBox(hwnd, TEXT("test"), TEXT("MEssage"), MB_OK);
    TCHAR address[MAX_PATH] = {0};
    // int OpenFileName = {0};
    OPENFILENAME opfn = {0};
    opfn.lStructSize = sizeof(opfn);
    opfn.hwndOwner = hwnd;
    opfn.lpstrDefExt = TEXT("iso");
    opfn.lpstrFilter = TEXT("All Files\0*.iso\0");
    opfn.lpstrFile = address;
    opfn.nMaxFile = MAX_PATH;
    opfn.Flags = OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR;

    int res = GetSaveFileName(&opfn);

    if (res != 0)
    {
        LPCSTR text = address;
        SetWindowText(displ_hwnd, text);

    }
}
