' usage: wscript.exe //B //Nologo run_hidden.vbs <batch.cmd>
' Runs the batch file through cmd.exe completely hidden (SW_HIDE, no console window)
' and returns its exit code.
Set sh = CreateObject("WScript.Shell")
If WScript.Arguments.Count = 0 Then WScript.Quit 2
bf = WScript.Arguments(0)
WScript.Quit sh.Run("cmd.exe /c """ & bf & """", 0, True)
