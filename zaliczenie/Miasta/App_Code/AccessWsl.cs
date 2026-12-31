using System;
using System.Data;
using System.Diagnostics;
using System.IO;


// Mono nie implementuje OleDb. Pod WSL zapytanie wykonuje Windows PowerShell x86.
public static class AccessWsl
{
    private static string Uruchom(string program, string argumenty)
    {
        var start = new ProcessStartInfo(program, argumenty);
        start.UseShellExecute = false;
        start.RedirectStandardOutput = true;
        using (Process p = Process.Start(start))
        {
            string wynik = p.StandardOutput.ReadToEnd();
            p.WaitForExit();
            if (p.ExitCode != 0)
                throw new DataException("Nie udało się odczytać bazy Access.");
            return wynik.Trim();
        }
    }

    public static DataTable Pobierz(string plik, string sql, int? id)
    {
        string sciezka = Uruchom("/usr/bin/wslpath", "-w \"" + plik + "\"");
        string skrypt = "$ErrorActionPreference='Stop'\n" +
            "$plik='" + sciezka.Replace("'", "''") + "'\n" +
            "$sql='" + sql.Replace("'", "''") + "'\n" +
            "$id=" + (id.HasValue ? id.ToString() : "$null") + "\n" +
            File.ReadAllText(Path.Combine(Path.GetDirectoryName(plik), "Odczyt.ps1"));
        string xml = Uruchom("/mnt/c/Windows/SysWOW64/WindowsPowerShell/v1.0/powershell.exe",
            "-NoProfile -NonInteractive -Command \"" + skrypt.Replace(@"\", @"\\") + "\"");
        DataTable tabela = new DataTable();
        using (var dane = new MemoryStream(Convert.FromBase64String(xml)))
            tabela.ReadXml(dane);
        return tabela;
    }
}
