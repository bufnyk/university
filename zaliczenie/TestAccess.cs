using System;
using System.Data;
using System.IO;

class TestAccess
{
    static void Main()
    {
        string plik = Path.GetFullPath("Miasta/App_Data/Miasta.mdb");
        string sql = "SELECT * FROM Miasta WHERE ID = ?";
        DataTable wynik = AccessWsl.Pobierz(plik, sql, 0);
        if (wynik.Rows.Count != 0)
            throw new Exception("Dla ID 0 oczekiwano pustego wyniku.");

        wynik = AccessWsl.Pobierz(plik, sql, 149);
        if (wynik.Rows.Count != 1 || wynik.Rows[0]["Miasto"].ToString() != "Kraków")
            throw new Exception("Niepoprawny odczyt dla ID 149.");
        Console.WriteLine("OK - pusty wynik i odczyt Krakowa");
    }
}
