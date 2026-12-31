Miasta – ASP.NET Web Forms, C# i Access

Na komputerze BOOSTDVD w terminalu Ubuntu (WSL) w katalogu zaliczenie
uruchom ./start.sh i otwórz http://127.0.0.1:51761/ w przeglądarce.
Ctrl+C zatrzymuje serwer. Po usunięciu tymczasowego środowiska Mono
zainstaluj w Ubuntu pakiet mono-devel (sudo apt install mono-devel).
Wariant WSL wymaga Windows PowerShell x86 i Jet 4.0. Serwer testowy
obsługuje wyłącznie formularz Default.aspx lokalnie na tym komputerze.

Na Windows z IIS Express x86 otwórz Start.cmd i http://localhost:51761/Default.aspx
lub otwórz folder Miasta jako Web Site w Visual Studio. Ten wariant używa
OleDb bezpośrednio. Na BOOSTDVD zasady kontroli aplikacji Windows blokowały
ładowanie biblioteki ASP.NET w IIS Express. Testy wykonano w WSL.

Test odczytu w WSL po instalacji mono-devel
mcs -r:System.Data -out:/tmp/TestAccess.exe TestAccess.cs Miasta/App_Code/AccessWsl.cs
mono /tmp/TestAccess.exe

Test strony wymaga Node.js, pakietu playwright-core i Chromium.
Ustaw zmienną CHROME na ścieżkę do Chromium i uruchom node test.cjs.
Skrypt zapisuje zrzuty w folderze zrzuty. Opcja --blad sprawdza start bez
bazy na osobnej kopii projektu, z której usunięto App_Data/Miasta.mdb.
