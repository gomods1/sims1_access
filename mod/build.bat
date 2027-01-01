@echo off
rem Builds the mod into mod\out\:
rem   SpeechHost.exe + prism.dll  (x64; owns the screen reader connection)
rem   version.dll                 (x86 proxy/loader; goes next to Sims.exe)
rem   SimsAccess.dll              (x86 mod core; goes into <game>\SimsAccess\)
rem   sounds\*.wav                (the cursors' sound cues, made with genny from sounds\batch.json)
rem   docs\<tag>.html             (the player's manual, from docs\manual\*.md by tools\build_docs.py)
rem   anims\<tag>.tsv            (what the game's animations mean: the Sims 2 mod's tools\anim_keys.py merge)
rem Usage: build.bat [deploy | quick]
rem   deploy copies the files into the game folder and creates SimsAccess\dev.txt, which enables
rem   hot reload of SimsAccess.dll while the game runs and verbose logging. Files in use
rem   (version.dll and SpeechHost.exe while the game runs) are skipped with a note.
rem   quick compiles only the core files that changed and deploys SimsAccess.dll alone (the dev loop;
rem   build with deploy once first, and again before a release).
setlocal
set ROOT=%~dp0
set OUT=%ROOT%out
rem PRISM, VCVARS and GAME may come from the environment (the release workflow sets PRISM); else
rem tools\paths.py finds them on this PC.
if not defined PRISM for /f "usebackq delims=" %%p in (`python "%ROOT%..\tools\paths.py" prism`) do set "PRISM=%%p"
set MH=%ROOT%third_party\minhook
if not defined VCVARS set VCVARS="C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
if not exist %VCVARS% for /f "usebackq delims=" %%v in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find VC\Auxiliary\Build\vcvarsall.bat`) do set VCVARS="%%v"
if not defined GAME for /f "usebackq delims=" %%p in (`python "%ROOT%..\tools\paths.py" exe`) do set "GAME=%%p"
if not "%1"=="" if not defined GAME echo the game was not found: set GAME& exit /b 1
set CXXFLAGS=/nologo /std:c++17 /O2 /W3 /MT /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN
for %%d in ("%OUT%" "%OUT%\obj64" "%OUT%\obj32" "%OUT%\objmh") do if not exist %%d mkdir %%d

if /i "%1"=="quick" goto quick

rem ---- x64: SpeechHost ----
setlocal
call %VCVARS% x64 >nul 2>&1 || exit /b 1
cl %CXXFLAGS% /EHsc /DUNICODE /D_UNICODE /I"%PRISM%\include" /Fo"%OUT%\obj64\\" ^
   "%ROOT%speechhost\speech_host.cpp" /Fe"%OUT%\SpeechHost.exe" ^
   /link /SUBSYSTEM:WINDOWS shell32.lib ole32.lib xaudio2.lib || exit /b 1
endlocal
copy /y "%PRISM%\dynamic\release\bin\prism.dll" "%OUT%\" >nul

rem ---- x86: MinHook, loader, core ----
setlocal
call %VCVARS% x86 >nul 2>&1 || exit /b 1
cl /nologo /c /O2 /MT /W3 /I"%MH%\include" /Fo"%OUT%\objmh\\" ^
   "%MH%\src\buffer.c" "%MH%\src\hook.c" "%MH%\src\trampoline.c" "%MH%\src\hde\hde32.c" || exit /b 1
lib /nologo /out:"%OUT%\objmh\minhook.lib" "%OUT%\objmh\*.obj" || exit /b 1

cl %CXXFLAGS% /EHsc /LD /Fo"%OUT%\obj32\\" "%ROOT%loader\loader.cpp" /Fe"%OUT%\version.dll" ^
   /link /DEF:"%ROOT%loader\version.def" user32.lib bcrypt.lib || exit /b 1

rem /EHa: game calls are wrapped in SEH (game::Guarded) and C++ objects must unwind through it.
set CORE=%ROOT%core
rem /MP: the core's files in parallel (a full build takes about 20 s).
cl %CXXFLAGS% /MP12 /Zi /EHa /LD /I"%MH%\include" /Fo"%OUT%\obj32\\" /Fd"%OUT%\obj32\core.pdb" ^
   "%CORE%\main.cpp" "%CORE%\util\*.cpp" "%CORE%\lang\*.cpp" "%CORE%\speech\*.cpp" "%CORE%\input\*.cpp" ^
   "%CORE%\game\*.cpp" "%CORE%\nav\*.cpp" /Fe"%OUT%\SimsAccess.dll" ^
   /link /DEBUG /MAP:"%OUT%\SimsAccess.map" /PDB:"%OUT%\SimsAccess.pdb" "%OUT%\objmh\minhook.lib" user32.lib advapi32.lib shell32.lib ole32.lib || exit /b 1
endlocal

rem ---- the manual (pandoc) ----
python "%ROOT%..\tools\build_docs.py" || exit /b 1

if /i not "%1"=="deploy" goto :eof
if not exist "%GAME%\SimsAccess" mkdir "%GAME%\SimsAccess"
copy /y "%OUT%\version.dll" "%GAME%\" >nul 2>&1 || echo note: version.dll in use, not replaced
copy /y "%OUT%\SimsAccess.dll" "%GAME%\SimsAccess\" >nul || exit /b 1
copy /y "%OUT%\SimsAccess.pdb" "%GAME%\SimsAccess\" >nul 2>&1
copy /y "%OUT%\SpeechHost.exe" "%GAME%\SimsAccess\" >nul 2>&1 || echo note: SpeechHost.exe in use, not replaced
copy /y "%OUT%\prism.dll" "%GAME%\SimsAccess\" >nul 2>&1 || echo note: prism.dll in use, not replaced
if not exist "%GAME%\SimsAccess\sounds" mkdir "%GAME%\SimsAccess\sounds"
copy /y "%ROOT%sounds\*.wav" "%GAME%\SimsAccess\sounds\" >nul || exit /b 1
if not exist "%GAME%\SimsAccess\docs" mkdir "%GAME%\SimsAccess\docs"
copy /y "%OUT%\docs\*.html" "%GAME%\SimsAccess\docs\" >nul || exit /b 1
if not exist "%GAME%\SimsAccess\anims" mkdir "%GAME%\SimsAccess\anims"
if exist "%ROOT%anims\*.tsv" copy /y "%ROOT%anims\*.tsv" "%GAME%\SimsAccess\anims\" >nul
if not exist "%GAME%\SimsAccess\dev.txt" echo hot reload of SimsAccess.dll and verbose logging> "%GAME%\SimsAccess\dev.txt"
echo deployed to %GAME%
endlocal
goto :eof

rem ---- quick: the changed core files only ----
:quick
set CORE=%ROOT%core
python "%ROOT%..\tools\stale.py" "%OUT%\obj32" "%OUT%\compile.rsp" "%OUT%\link.rsp" "%OUT%\SimsAccess.dll"
set STALE=%ERRORLEVEL%
if %STALE%==2 goto quickcopy
if %STALE%==1 exit /b 1
call %VCVARS% x86 >nul 2>&1 || exit /b 1
if %STALE%==3 goto quicklink
cl %CXXFLAGS% /MP12 /Zi /EHa /c /I"%MH%\include" /Fo"%OUT%\obj32\\" /Fd"%OUT%\obj32\core.pdb" @"%OUT%\compile.rsp" || exit /b 1
:quicklink
link /nologo /DLL /DEBUG /MAP:"%OUT%\SimsAccess.map" /PDB:"%OUT%\SimsAccess.pdb" /OUT:"%OUT%\SimsAccess.dll" ^
   @"%OUT%\link.rsp" "%OUT%\objmh\minhook.lib" user32.lib advapi32.lib shell32.lib ole32.lib || exit /b 1
:quickcopy
copy /y "%OUT%\SimsAccess.dll" "%GAME%\SimsAccess\" >nul || exit /b 1
copy /y "%OUT%\SimsAccess.pdb" "%GAME%\SimsAccess\" >nul 2>&1
echo core deployed to %GAME%
endlocal
