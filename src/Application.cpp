#define NOMINMAX
#include <windows.h>

#include <GL/freeglut.h>

#include "Application.h"
#include "Renderer.h"
#include "PolylineModel.h"

namespace
{
    constexpr int MENU_LINE = 1001;
    constexpr int MENU_ARC = 1002;
    constexpr int MENU_FINISH = 1003;
    constexpr int MENU_CONTINUE = 1004;
    constexpr int MENU_UNDO = 1005;
    constexpr int MENU_REDO = 1006;
    constexpr int MENU_CLEAR = 1007;
    constexpr int MENU_SHOW_GRID = 1008;
    constexpr int MENU_SHOW_POINTS = 1009;

	constexpr const char* WindowTitle = "Grzegorz Globisz";

    PolylineModel Model;

    bool ShowGrid = false;
    bool ShowPoints = false;

    int WindowWidth = 700;
    int WindowHeight = 500;
}

void RequestRedraw()
{
    glutPostRedisplay();
}

HWND GetApplicationWindowHandle()
{
    HWND hwnd = FindWindowA(nullptr, WindowTitle);

    if (hwnd == nullptr)
        hwnd = GetForegroundWindow();

    if (hwnd == nullptr)
        hwnd = GetActiveWindow();

    return hwnd;
}

void ExecuteMenuCommand(int command)
{
    switch (command)
    {
        case MENU_LINE:
            Model.SetMode(DrawMode::Line);
            break;

        case MENU_ARC:
            Model.SetMode(DrawMode::Arc);
            break;

        case MENU_FINISH:
            Model.Finish();
            break;

        case MENU_CONTINUE:
            Model.ContinueDrawing();
            break;

        case MENU_UNDO:
            Model.Undo();
            break;

        case MENU_REDO:
            Model.Redo();
            break;

        case MENU_CLEAR:
            Model.Clear();
            break;

        case MENU_SHOW_GRID:
            ShowGrid = !ShowGrid;
            break;

        case MENU_SHOW_POINTS:
            ShowPoints = !ShowPoints;
            break;

        default:
            break;
    }

    RequestRedraw();
}

void ShowContextMenu()
{
    HMENU menu = CreatePopupMenu();

    AppendMenuA(
        menu,
        MF_STRING | (Model.GetMode() == DrawMode::Line ? MF_CHECKED : MF_UNCHECKED),
        MENU_LINE,
        "Line"
    );

    AppendMenuA(
        menu,
        MF_STRING | (Model.GetMode() == DrawMode::Arc ? MF_CHECKED : MF_UNCHECKED),
        MENU_ARC,
        "Arc"
    );

    AppendMenuA(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuA(
        menu,
        MF_STRING | (ShowGrid ? MF_CHECKED : MF_UNCHECKED),
        MENU_SHOW_GRID,
        "Show grid"
    );

    AppendMenuA(
        menu,
        MF_STRING | (ShowPoints ? MF_CHECKED : MF_UNCHECKED),
        MENU_SHOW_POINTS,
        "Show points"
    );

    AppendMenuA(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuA(
        menu,
        MF_STRING | (Model.HasAnyPoint() && !Model.IsFinished() ? MF_ENABLED : MF_GRAYED),
        MENU_FINISH,
        "Finish\tEnter"
    );

    AppendMenuA(
        menu,
        MF_STRING | (Model.IsFinished() ? MF_ENABLED : MF_GRAYED),
        MENU_CONTINUE,
        "Continue\tEsc"
    );

    AppendMenuA(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuA(
        menu,
        MF_STRING | (Model.CanUndo() ? MF_ENABLED : MF_GRAYED),
        MENU_UNDO,
        "Undo\tCtrl+Z"
    );

    AppendMenuA(
        menu,
        MF_STRING | (Model.CanRedo() ? MF_ENABLED : MF_GRAYED),
        MENU_REDO,
        "Redo\tShift+Ctrl+Z"
    );

    AppendMenuA(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuA(menu, MF_STRING, MENU_CLEAR, "Clear");

    POINT cursorPosition;
    GetCursorPos(&cursorPosition);

    HWND hwnd = GetApplicationWindowHandle();

    if (hwnd != nullptr)
        SetForegroundWindow(hwnd);

    int selected = TrackPopupMenu(
        menu,
        TPM_RETURNCMD | TPM_RIGHTBUTTON,
        cursorPosition.x,
        cursorPosition.y,
        0,
        hwnd,
        nullptr
    );

    DestroyMenu(menu);

    if (selected != 0)
    {
        ExecuteMenuCommand(selected);
    }
}

void DisplayCallback()
{
    RenderFrame(Model, ShowGrid, ShowPoints);
}

void ReshapeCallback(int width, int height)
{
    WindowWidth = width;
    WindowHeight = height;

    ResizeViewport(width, height);
    RequestRedraw();
}

void MouseCallback(int button, int state, int x, int y)
{
    if (state != GLUT_DOWN)
        return;

    if (button == GLUT_RIGHT_BUTTON)
    {
        ShowContextMenu();
        return;
    }

    if (button == GLUT_LEFT_BUTTON)
    {
        Vec2 p;
        p.x = x;
        p.y = y;

        Model.AddPoint(p);
        RequestRedraw();
    }
}

void PassiveMotionCallback(int x, int y)
{
    Vec2 p;
    p.x = x;
    p.y = y;

    if (Model.SetPreview(p))
    {
        RequestRedraw();
    }
}

void KeyboardCallback(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    int modifiers = glutGetModifiers();

    if (key == 13)
    {
        Model.Finish();
        RequestRedraw();
        return;
    }

    if (key == 27)
    {
        Model.ContinueDrawing();
        RequestRedraw();
        return;
    }

    if (key == 26)
    {
        if ((modifiers & GLUT_ACTIVE_SHIFT) != 0)
        {
            Model.Redo();
        }
        else
        {
            Model.Undo();
        }

        RequestRedraw();
        return;
    }

    if (key == 25)
    {
        Model.Redo();
        RequestRedraw();
        return;
    }
}

void InitializeApplication(int argc, char** argv)
{

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_MULTISAMPLE);
    glutInitWindowSize(WindowWidth, WindowHeight);
    glutCreateWindow(WindowTitle);

    InitializeRenderer();
    ResizeViewport(WindowWidth, WindowHeight);

	glutDisplayFunc(DisplayCallback);
    glutReshapeFunc(ReshapeCallback);
    glutMouseFunc(MouseCallback);
    glutPassiveMotionFunc(PassiveMotionCallback);
    glutKeyboardFunc(KeyboardCallback);
}

void RunApplication()
{
    glutMainLoop();
}