@echo off

call :DeleteDir .vs
call :DeleteDir Build
call :DeleteFile Game\gwl.log
call :DeleteFile Game\imgui.ini

@echo 不要なファイルの削除が完了しました
@pause

@exit


:DeleteDir

if exist %1 (
	@echo %1の削除
	rmdir /s /q %1
)

@exit /b

:DeleteFile

if exist %1 (
	@echo %1の削除
	del %1
)

@exit /b