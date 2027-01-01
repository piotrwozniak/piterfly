# Jak obsługiwać piterfly z czytnikiem ekranu

Wersja 1.3.0 współpracuje z bezpłatnym [FM-1 Screen Reader Charlesa Vestala](https://charlesvestal.github.io/fm1-reader/). Komunikaty są po angielsku. Głos słychać na komputerze. Możesz używać własnego czytnika ekranu albo głosu strony. FM-1 nadal wysyła muzykę przez USB Audio i wyjście analogowe.

## Pierwsze połączenie

1. Potrzebujesz FM-1 z zainstalowaną wersją 1.3.0, komputera i kabla USB do transmisji danych. Odłącz hub z instrumentami. Podłącz FM-1 bezpośrednio do komputera w trybie USB Device.
2. Otwórz [stronę czytnika](https://charlesvestal.github.io/fm1-reader/) w Chrome lub Edge. Klawisz Tab przenosi do następnej kontrolki. Shift z Tab wraca do poprzedniej. Enter lub spacja uruchamia przycisk.
3. Dla VoiceOver lub NVDA wybierz **My own screen reader**. Pozostaw okno czytnika na pierwszym planie. Jeżeli wolisz głos strony, wybierz **This page's voice** i głos angielski.
4. Uruchom **Connect**. Zezwól przeglądarce na dostęp do MIDI, w tym komunikatów SysEx. Po nawiązaniu połączenia usłyszysz opis aktualnego ekranu.
5. Czytnik automatycznie pobiera słownik dla tej wersji firmware. Jeżeli słyszysz nierozwinięte skróty, [pobierz słownik](https://piotrwozniak.github.io/piterfly/words/4b5ae9a6f8.json) i wskaż go przyciskiem **Use a words file**.
6. Wybierz **Read the whole screen**. Na ekranie HOME usłyszysz grupę ścieżek, numer ścieżki, instrument lub zestaw perkusyjny oraz funkcje pokręteł. Następny komunikat poda stan odtwarzania, pattern, tempo i oktawę.

## Powtarzanie komunikatów

Kiedy skróty jednoliterowe są aktywne, a fokus znajduje się poza polem tekstowym lub ustawieniami, W odczytuje ekran, A powtarza ostatnią wypowiedź, S zatrzymuje mowę, a V włącza lub wyłącza głos. Jeśli czytnik przechwytuje literę, skorzystaj z przycisku na stronie. Odczyt ekranu przydaje się także po zakończeniu kopii zapasowej.

## Pierwsze ćwiczenie bez patrzenia na ekran

Ćwicz na pustym projekcie. Dłuższe przytrzymanie REC może wyczyścić ścieżkę.

1. Krótko naciśnij HOME. Obracaj PRESETS po jednym skoku. Ścieżki od 1 do 6 to syntezatory. Ścieżki 7 i 8 to perkusje. ALGORITHM zmienia brzmienie lub zestaw.
2. Na HOME cztery pokrętła sterują kolejno swingiem, głośnością, liczbą kroków i panoramą. Obróć drugie pokrętło i zatrzymaj rękę. Usłyszysz ostatnią wartość. Po zmianie strony przez SELECT odczekaj chwilę.
3. Przytrzymaj SEQ. Naciśnij i puść dwunasty biały klawisz. Dla pustego kroku usłyszysz „Step 12 on”. Ponowne naciśnięcie wyłącza krok. Przytrzymaj krok, aby zmienić nutę lub brzmienie, siłę uderzenia, liczbę powtórzeń i przesunięcie w czasie. ALGORITHM wybiera parametr do zapisania na kroku, PRESETS ustawia jego wartość.
4. Na stronie NOTES pokrętła wybierają krok, wysokość nuty, długość i siłę. PRESETS zmienia powiększenie, ALGORITHM wybiera ścieżkę. Podczas odtwarzania czytnik pomija ruch kursora odtwarzania.
5. Przytrzymaj HOME, aby wejść do ustawień. SELECT zmienia sekcję, PRESETS przechodzi między wierszami. Usłyszysz numer pokrętła przypisanego do ustawienia. W odczyta też pozostałe ustawienia sekcji. OCT+ potwierdza, OCT− wraca.
6. Na stronie SONG obrót ALGORITHM otwiera bibliotekę. Pierwsze trzy pokrętła wybierają miejsce, pozycję w nazwie i znak. W odczyta również wolne miejsce. SAVE zapisuje, OCT+ wczytuje, OCT− usuwa. REC dwukrotnie rozpoczyna nowy utwór roboczy. Kiedy usłyszysz prośbę o potwierdzenie, powtórz czynność tylko wtedy, gdy chcesz ją wykonać.

## Gdy nie słychać głosu

Sprawdź wyjście dźwiękowe komputera, aktywne okno, kabel, uprawnienie MIDI i wybór głosu. Tryb USB Host rozłącza czytnik. Aby go wyłączyć z normalnego trybu gry, przytrzymaj HOME. Menu zaczyna się od sekcji Screen. Obróć SELECT o trzy oddzielne skoki w prawo, z krótką pauzą po każdym. W sekcji USB przekręć trzecie pokrętło w lewo. Zamknij menu przez OCT−. Ponownie wybierz Connect.

Podczas aktualizacji i w trybie odzyskiwania czytnik nie działa. Poczekaj na ponowne uruchomienie. Jeśli połączenie przerwała kopia zapasowa lub eksport, poczekaj na zakończenie operacji i ponów odczyt.

## Sprawdzenie z VoiceOver na Macu

Włącz VoiceOver przez Command i F5 albo w ustawieniach dostępności. W Chrome przechodź między elementami przez Control, Option i strzałkę w prawo. Control, Option i spacja aktywują wybrany element. Wykonaj pierwsze połączenie z opcją My own screen reader. Pozostaw kartę na pierwszym planie.

## Sprawdzenie z NVDA w Windows

Uruchom NVDA i Chrome lub Edge. Przejdź do Connect klawiszem Tab i naciśnij Enter. Wybierz My own screen reader. Skrót NVDA i spacja przełącza między trybem przeglądania a trybem formularza. Zamiast liter możesz użyć przycisków czytnika.

Na obu systemach wykonaj ćwiczenie bez sprawdzania wyświetlacza. Sprawdź ponowne połączenie po odpięciu kabla, szybkie zmiany stron i ostrzeżenie przy próbie usunięcia testowego utworu. Zatrzymaj się po pierwszym ostrzeżeniu. Nie potwierdzaj usunięcia. Zanotuj system, przeglądarkę, czytnik, kolejność działań i treść komunikatu. Są to scenariusze do sprawdzenia na urządzeniu.
