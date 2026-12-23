@echo off
setlocal
cd /d "%~dp0"
if not defined VSCMD_VER call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if not exist obj mkdir obj
set L=..\..\firmware\Middlewares\lumen
cl /nologo /utf-8 /std:c11 /O2 /MT /LD /Gy /Foobj\ /Ihost /I%L%\core /I%L%\widget /I%L%\fonts /I%L%\third_party\u8g2\csrc /DLM_COMPACT_UI=1 /DLM_MAX_STACK=3 /DLM_MAX_OVERLAYS=2 /DLM_EVQ_SIZE=8 /DLM_MAX_SUBSCRIBERS=3 /DLM_MENU_MAX_ITEMS=6 /DLM_ROLL_MAX=6 host\replay.c ..\..\firmware\Core\Src\app_light.c ..\..\firmware\Core\Src\app_settings.c %L%\core\*.c %L%\widget\*.c %L%\fonts\*.c %L%\third_party\u8g2\csrc\*.c /link /OPT:REF /OUT:oled.dll /IMPLIB:obj\oled.lib
exit /b %errorlevel
