@echo off
IF NOT EXIST apollo_inst.exe xcopy /Y /D ..\x64\Release\apollo_inst.exe .
IF NOT EXIST ..\bin mkdir ..\bin
IF NOT EXIST ..\lib mkdir ..\lib
apollo_inst -v ..\x64\Debug\*.exe ..\bin
apollo_inst -v ..\x64\Release\*.exe ..\bin
apollo_inst -v ..\x64\Debug\*.lib ..\lib
apollo_inst -v ..\x64\Release\*.lib ..\lib
