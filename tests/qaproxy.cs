// Test-only DOSBox proxy for tests/packageqa.ps1 (never packaged).
// The unmodified RUN_NEURO86.bat is pointed at this executable through DOSBOX_EXE.
// It starts the real emulator named by NEURO86_TEST_EMULATOR with the launcher's
// own arguments, inserting two commands before the first "-c": mount the folder
// NEURO86_TEST_KEYS as K: and run K:\EXITKEYS.COM, which queues Esc, Enter in the
// BIOS keyboard buffer. This is scripted BIOS input, not physical input.
// Build: csc /nologo /out:proxy.exe tests\qaproxy.cs
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Text;

static class QaProxy
{
    static string Quote(string a)
    {
        if (a.Length > 0 && a.IndexOfAny(new[] { ' ', '\t', '"' }) < 0) return a;
        return "\"" + a.Replace("\"", "\\\"") + "\"";
    }

    static int Main(string[] args)
    {
        string emulator = Environment.GetEnvironmentVariable("NEURO86_TEST_EMULATOR");
        string keys = Environment.GetEnvironmentVariable("NEURO86_TEST_KEYS");
        if (string.IsNullOrEmpty(emulator) || string.IsNullOrEmpty(keys))
        {
            Console.Error.WriteLine("qaproxy: NEURO86_TEST_EMULATOR and NEURO86_TEST_KEYS are required");
            return 2;
        }
        var list = new List<string>(args);
        int at = list.IndexOf("-c");
        if (at < 0)
        {
            Console.Error.WriteLine("qaproxy: launcher passed no -c command");
            return 2;
        }
        list.InsertRange(at, new[] { "-c", "mount k \"" + keys + "\"", "-c", "k:\\EXITKEYS.COM" });
        var sb = new StringBuilder();
        foreach (string a in list) { if (sb.Length > 0) sb.Append(' '); sb.Append(Quote(a)); }
        var psi = new ProcessStartInfo(emulator, sb.ToString()) { UseShellExecute = false };
        using (Process p = Process.Start(psi))
        {
            if (!p.WaitForExit(120000)) { p.Kill(); Console.Error.WriteLine("qaproxy: emulator timeout"); return 3; }
            return p.ExitCode;
        }
    }
}
