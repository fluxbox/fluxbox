title: fluxbox
section: 1
date: 2007-04-21
source: fluxbox
volume: Fluxbox Manual
author: Henrik Kinnunen

# NAME

fluxbox - Ein schneller, hochkonfigurierbarer Fenstermanager fuer X11

# SYNOPSIS

_fluxbox_ \[-v | -version] \[-h | -help] \[-i | -info]

_fluxbox_ \[-rc rcfile] \[-log logfile] \[-display display] \[-screen
scr,scr|all] \[-verbose]

# BESCHREIBUNG

fluxbox(1) stellt unter anderem konfigurierbare Fensterverzierungen, ein Menue
zum starten von Anwendungen sowie eine Toolbar, welche den Namen der aktuellen
Arbeitsflaeche, ausgewaehlte Fenster und die aktuelle Uhrzeit anzeigt. Ueber ein
Arbeitsflaechenmenue koennen Arbeitsflaechen hinzugefuegt, entfernt oder
umbenannt werden. Der Slit ermoeglicht kleine Anwendungen anzudocken, als
Beispiel seien die bbtools oder Dockapps genannt.

fluxbox(1) kann Fenster in die Toolbar minimieren und zusaetzlich ins _Icons_
Untermenue des Arbeitsflaechenmenues hinzufuegen. Ein einziger Klick und die
Fenster sind wieder da. Ein Doppelklick auf den Fenstertitel und das Fenster
wird auf/abgerollt, will heissen: nur noch der Fenstertitel ist sichtbar.

fluxbox(1) verwendet eine eigene Graphikklasse um die benoetigten Graphiken
darzustellen. Mit Farbschemadateien kann der Nutzer den Desktop bis ins Detail
persoenlich gestalten. Farbschemata von Blackbox 0.65 (oder aelter) koennen in
fluxbox verwendet werden, so dass bei einer Umstellung von blackbox das Aussehen
genau gleich bleibt.

fluxbox(1) unterstuetzt weitgehend die EWMH Spezifikationen sowie andere
Standards der Fensterverwaltung. Das ermoeglicht eine einheitliche Ansteuerung
aller Fenstermanager und vereinfacht die Interoperabilitaet zwischen
verschiedenen Anwendungen, Werkzeugen und Desktops.

# OPTIONS

-display display
:   Startet fluxbox auf der angegebenen Anzeige. Von fluxbox gestartete
    Anwendungen uebernehmen diese Einstellung

-h, -help
:   Zeigt eine Kurzhilfe mit den typischen Optionen an

-i, -info
:   Zeigt wichtige Informationen wie die Version sowie einkompilierte Funktionen
    an

-log logfile
:   fluxbox wird das angegebene Logfile benutzen

-rc rcfile
:   fluxbox verwendet eine andere Konfigurationsdatei als ~/.fluxbox/init

-v, -version
:   Zeigt die Versionsnummer an

-screen scr,scr|all
:   fluxbox wird auf den angegebenen screens ausgefuehrt

-verbose
:   fluxbox gibt waehrend der Laufzeit zusaetzliche Informationen aus

# FLUXBOX STARTEN

fluxbox(1) bringt ein weiteres Programm namens startfluxbox(8) mit, welches sich
ueblicherweise in dem selben Verzeichnis befindet wie fluxbox selber. Dieses
Skript ermoeglicht es, zusaetzliche Variablen und Optionen anzupassen. fluxbox
sollte ueber startfluxbox gestartet werden, ergo kann man "exec startfluxbox" in
der ~/.xinitrc oder ~/.xsession (je nach verwendeter Distribution oder
verwendetem Desktopmanager) als letzten Befehl eintragen. Dabei muss sich
startfluxbox und fluxbox in $PATH befindet, was ueblicherweise der Fall ist.

fluxbox -i zeigt die von fluxbox(1) verwendeten Standarddateien und Optionen an.
Diese Dateien koennen fuer Systemweite Einstellungen / Menues verwendet werden,
die dann fuer alle Anwender gelten.

Beim Beenden oder Neustarten speichert fluxbox die Anwendereinstellungen in der
Datei ~/.fluxbox/init Die Einstellungen koennen von Hand mit einem Texteditor
oder ueber die verschiedenen fluxboxmenues konfiguriert werden.

# FLUXBOX BENUTZEN

Viele Nutzer, die sich eine Desktopumgebung wie Gnome oder KDE gewohnt sind,
sind beim ersten Start von fluxbox ein wenig ueberrascht, da sich fast nichts
auf dem Bildschirm befindet. fluxbox ist auf auf Schnelligkeit und
Konfigurierbarkeit getrimmt, ergo wird man sicher ein wenig Zeit brauchen um
sich umzugewoehnen. Viele finden aber, dass sich der einmalige Zeitaufwand
durchaus lohnt.

Es folgt nun eine Kurzuebersicht ueber die allgemeinen Dinge in fluxbox. Wir
empfehlen allerdings, dass man die entsprechenden Abschnitte in dieser Anleitung
liest um sich mit den Details vertraut zu machen.

## Root Window (Main)

Beim ersten Start von fluxbox sieht man lediglich die Toolbar. Ein Rechtsklick
(dritter Mausknopf) auf den leeren Desktop bringt das RootMenue hervor. Ein
Klick auf den mittleren Mausknopf (zweiter Mausknopf, meist das Mausrad) bringt
das Arbeitsflaechenmenue hervor.

## RootMenue und das Arbeitsflaechenmenue

Ueber das RootMenue kann man Anwendungen starten und fluxbox konfigurieren. Das
Arbeitsflaechenmenue zeigt alle Fenster auf den einzelnen Arbeitsflaechen. Im
Abschnitt MENUES steht wie die beiden Menues angepasst werden koennen.

## Toolbar

Der Inhalt der Toolbar kann in der init Datei konfiguriert werden. Diese Datei
wird im Abschnitt RESSOURCEN genau beschrieben. In der Toolbar befindet sich
eine Kombination aus folgenden Werkzeugen:

- **Workspace Name**: Der Name der aktuellen Arbeitsflaeche
- **Iconbar**: Eine Liste der von fluxbox verwalteten Fenster
- **System Tray**: Systemabschnitt fuer Applets
- **Clock**: Uhrzeit und Datum (standardmaessig nur Uhrzeit)
- **Workspace Arrows**: Vorige/Naechste Arbeitsflaeche
- **Window Arrows**: Voriges/Naechstes Fenster (fokussieren)

## Slit

Der Slit wird von vielen nicht wahrgenommen, weil man ihn nicht sehen kann
solange er nicht Benutzt wird. Der Slit ist ein Ort an dem sich kleine Programme
andocken koennen. Applikationen wie gkrellm oder fbpager koennen anstelle von
Fenstern gedockte Applikationen sein. Dem Slit ist in dieser Anleitung weiter
unten ein ganzer Abschnitt gewidmet.

## Ebenen

Fenster auf einer hoeheren Ebene werden automatisch oberhalb von denen auf
tieferen Ebenen platziert, unabhaengig vom Fokus. Nebst den Fenstern koennen
auch der Slit und die Toolbar auf eine Ebene gelegt werden. Anwendungen koennen
mit Hilfe der 'apps' Datei oder ueber das Fenstermenue einer Ebene zugewiesen
werden. Mehr ueber die 'apps' Datei steht im ANWENDUNGEN Abschnitt, mehr ueber
das Fenstermenue im Abschnitt MENU. Die Ebenen werden im gleichnamigen Abschnitt
genauer behandelt. fluxbox platziert Fenster auf folgenden Ebenen: (von oben
nach unten)

- ueberDock
- Dock
- Oben
- Normal
- Unten
- Desktop

## Fokustyp

Maus- und Tastatureingaben werden jeweils an das Fenster mit Fokus weitergegeben
(Globale Tastenkuerzel ausgenommen). Ueber das fluxboxmenue kann das
Fokusverhalten festgelegt werden. Im Abschnitt FOKUS sind die verschiedenen
Modelle genauer beschrieben.

## Fenster

Ein Linksklick auf einen beliebigen Teil des Fensterrahmens bringt das Fenster
in den Vordergrund. Wird die Maus dabei bewegt kann das Fenster verschoben
werden. ueber die unteren Ecken kann das Fenster so auch vergroessert oder
verkleinert werden. Ein Klick mit der mittleren Maustaste legt das Fenster unter
alle anderen. Ein Rechtsklick auf den Fenstertitel blendet das Fenstermenue ein,
welches im Abschnitt MENU genauer beschrieben wird.

## Reiter (Tabs)

fluxbox ermoeglicht es Fenster zu gruppieren, indem man ein Fenster mit der
mittleren Maustaste packt und in ein anderes zieht. Dieses tabben ermoeglicht es
mehrere Anwendungen an einem zentralen Ort zu haben und gleichzeitig zu
verschieben/vergroessern/verkleinern. Standardmaessig werden die Reiter
ausserhalb des Fensters angezeigt, sie koennen allerdings auch in den
Fenstertitel eingebettet werden. Die Konfiguration der Reiter wird im Abschnitt
REITEROPTIONEN erlaeutert.

# MENU

fluxbox installiert eine Standard-Menuedatei unter @pkgdatadir/menu. Beim Aufruf
von fluxbox -i wird diese mit Pfad angezeigt. Dieses Systemweite Menue gilt fuer
alle Nutzer. Es ist natuerlich moeglich, dass jeder Nutzer seine eigene
Menuedatei hat. Diese liegt normalerweise unter ~/.fluxbox/menu. In der
~/.fluxbox/init Datei wird angegeben welche Menuedatei fluxbox verwenden soll.
Die Option dazu ist:

```
session.menuFile: <menufile>
```

Um eine Aenderung daran wirksam werden zu lassen, muss fluxbox neu gestartet
werden. Vorher sollte man sicherstellen, dass die Menuedatei korrekt ist und von
fluxbox verwendet werden kann. Aenderungen in der Menuedatei selber erfordern
keinen Neustart, sie werden von fluxbox sofort uebernommen.

In saemtlichen Menues hat man die Moeglichkeiten von typeahead, will heissen man
kann Eintraege auch durch schreiben der ersten paar Buchstaben auswaehlen. Der
aktuelle Eintrag wird dabei jeweils von fluxbox unterstrichen. Die
Tabulator-Taste oeffnet ein Untermenue wenn die Zeichenfolge einmalig ist,
backspace schliesst, wenn nichts getippt wurde, das aktuell geoeffnete Menue.

## Root Menu

Das Rootmenue wird unter anderem verwendet, um fluxbox zu konfigurieren. Die
meisten Konfigurationen koennen auch von Hand in der 'init' Datei durchgefuehrt
werden. Allerdings ist die Verwendung des Rootmenues meist schneller als einen
Texteditor zu nutzen und die entsprechende Einstellung zu suchen. Es folgen die
wichtigsten Menuepunkte:

- **Configure**: In dem Untermenue koennen die meisten Einstellungen bezueglich
  dem Verhalten von fluxbox und den Werkzeugen vorgenommen werden.

- **System Styles**: Hier werden die Systemweiten Farbschemata gelistet. Ein
  einfaches Auswaehlen per Mausklick reicht, allerdings muss je nach dem welche
  Elemente von den Stilaenderungen betroffen sind fluxbox neu gestartet werden.
  Die Farbschemata befinden sich unter @pkgdatadir@/styles/ bei einer
  Standardinstallation. Mit fluxbox -i kann man das ueberpruefen.

- **User Styles**: Die Farbschemata, die sich unter ~/.fluxbox/styles befinden
  werden hier aufgelistet.

- **Workspace List**: Listet die eingerichteten Arbeitsflaechen und die sich
  darauf befindenden Fenster auf

- **Tools**: Diverse kleine Werkzeuge die von fluxbox mitgeliefert werden, zum
  Beispiel um eine Arbeitsflaeche umzubenennen.

- **Window**: Kann verwendet werden um zu einem anderen Fenstermanager oder
  einer Desktopumgebung umzuschalten. fluxbox wird dabei beendet, die Fenster
  aber nicht geschlossen.

- **Lock Screen**: Sperrt den Bildschirm

- **fluxbox Command**: Ein kleiner Dialog um einen Befehl auszufuehren

- **Reload Config**: Liest die Konfigurationsdateien neu ein

- **Restart**: Startet fluxbox neu. Saemtliche Konfigurationsdateien werden neu
  eingelesen, alle graphischen Elemente neu gezeichnet. Die Anwendungen werden
  dabei nicht geschlossen.

- **Exit**: Beendet fluxbox und den X Server

## Konfigurationsmenue

Hier kann fluxbox konfiguriert werden. Die Verwendung dieses Menues ist meist
schneller als das editieren der init Datei und sollte von daher bevorzugt
werden. Zudem entfaellt so die Moeglichkeit eines Tippfehlers. Die Bezeichnungen
sind: Deutsche uebersetzung / Original

- **Fokustyp / Focus Model**: Mehr dazu unter FOKUSTYP am Ende dieser Anleitung

- **Tab-Einstellungen / Tab Options**: Ermoeglicht die Konfiguration der Reiter
  (Tabs)

- **Slit / Slit**: Damit kann der Slit konfiguriert werden. Mehr dazu steht im
  Abschnitt SLIT

- **Toolbar / Toolbar**: Alles dazu steht im Abschnitt TOOLBAR, unter Toolbar
  ueber das Menue konfigurieren.

- **Bilddithering / image dithering**: Bilddithering aktivieren/deaktvieren

- **Fensterinhalt beim Verschieben anzeigen / Opaque Window Moving**: Falls
  eingeschaltet, wird beim Verschieben von Fenstern deren Inhalt angezeigt,
  ansonsten nur der Fensterrahmen. Vor allem bei langsamen Rechnern nuetzlich.

- **Vollstaendig maximieren / Full Maximization**: Maximiert Fenster auf volle
  Bildschirmgroesse, auch wenn sie dabei unter/ueber den Slit oder die Toolbar
  geraten.

- **Neue Fenster fokussieren / Focus New Window**: Wenn diese Option aktiviert
  ist bekommt ein neu erstelltes Fenster automatisch den Fokus.

- **Fenster ueber Desktopgrenzen verschieben / Windows Warping**: Ermoeglicht es
  Fenster ueber mehrere Arbeitsflaechen zu verschieben.

- **Desktop mit Mausrad wechseln / Desktop MouseWheel Switching**: Das Mausrad
  wechselt die Arbeitsflaeche wenn sich die Maus ueber dem leeren Desktop oder
  der Toolbar befindet.

- **Fluechtige (Dialoge) Fenster dekorieren / Decorate Transient Windows**: Wenn
  diese Option aktiviert wird haben auch fluechtige Fenster, wie etwa
  Speicher-Dialoge oder aehniches, einen Rahmen und grips in den Ecken.

- **Klick holt in den Vordergrund / Click Raises**: Wenn diese Option aktiviert
  ist holt ein Klick auf einen beliebigen Fensterteil das Fenster in den
  Vordergrund. Ansonsten muss auf den Fenstertitel geklickt werden.

- **Transparenz / Transparency**: setzt Transparenzwerte fuer Fenster
  (fokussiert/unfokussiert) und das Menue

## Fenstermenue

Das Fenstermenue wird bei einem Rechtsklick auf den Fenstertitel oder den
Eintrag in der Toolbar angezeigt. Es enthaelt folgende Eintraege: (uebersetzt /
Original)

- **Senden an / Send To...**: Platziert das Fenster auf einer anderen
  Arbeitsflaeche. Wenn diese mit einem Mittelklick ausgewaehlt wird wechselt
  fluxbox sofort zu dieser Arbeitsflaeche.

- **Aufrollen / Shade**: Rollt das Fenster auf/ab (nur der Fenstertitel wird
  angezeigt).

- **Minimieren / Iconify**: Minimiert das Fenster. Es ist dann ueber das
  Arbeitsflaechenmenue oder die Toolbar anwaehlbar.

- **Maximieren / Maximize**: Maximiert ein Fenster. Je nach Maustaste wird das
  Fenster anders maximiert:

```
Taste 1  Normales Maximieren
Taste 2  Vertikales Maximieren
Taste 3  Horizontales Maximieren
```

- **Nach vorne / Raise**: Bringt das Fenster ganz nach vorne.

- **Nach hinten / Lower**: Setzt das Fenster ganz nach hinten.

- **Auf allen Desktops sichtbar / Stick**: Schaltet den Klebezustand des Fenster
  um. Wenn das Fenster auf klebrig (sticky) geschaltet ist wird es auf allen
  Arbeitsflaechen angezeigt.

- **Ebene / Layer**: Setzt das Fenster auf die angegebene Ebene.

- **Transparenz / Alpha**: Setzt den Transparenzwert des Fensters

- **Einstellungen merken / Remember...**: Legt fest welche Fenstereigenschaften
  dauerhaft in der apps Datei gespeichert werden sollen. Mehr dazu unter
  ANWENDUNGEN.

- **Close**: Schliesst die Anwendung.

## Arbeitsflaechenmenue

Das Arbeitsflaechenmenue erscheint bei einem Klick mit der mittleren Maustaste
auf den leeren Desktop. Es ermoeglicht das Hinzufuegen oder Entfernen einer
Arbeitslaeche. Zudem sind alle Arbeitsflaechen mit den sich darauf befindenden
Fenstern aufgelistet. Ein Mittelklick auf den Namen einer Arbeitsflaeche
schaltet auf diese um, ein Linksklick auf einen Fensternamen schaltet auf die
entsprechende Arbeitsflaeche und fokussiert das gewaehlte Fenster. Im Icons
Untermenue sind zudem alle minimierten Fenster gelistet.

## Menueverhalten

Das Verhalten des Menues kann in der Initdatei festgelegt werden. Die Optionen
sind folgende: (standardmaessig ist fuer beide 0 gesetzt):

```
session.screen0.menuDelay: <msec>
session.screen0.menuDelayClose: <msec>
```

## Menu Syntax

Eine Zeile in der Menue Datei besteht aus 4 Teilen:

```
[tag] (Bezeichnung) {Befehl|Dateiname} <icon>
```

Die Bezeichnung ist dabei jeweils der Text, der im Menue erscheint.

Tags sind:

\[begin] (Titel)
:   Dieser tag muss unbedingt gesetzt werden, er kennzeichnet den Anfang der
    Menuedatei. Der Titel des Menues kann man selber setzen.

\[end]
:   Kennzeichnet den Schluss eines Menues oder Untermenues. Mindestens ein end
    tag muss vorhanden sein, zusaetzlich muss jedes Untermenue mit einem end tag
    geschlossen weden.

\[exec] (Bezeichnung) \\{Befehl\\}
:   Fuegt einen Programm- oder Skriptaufruf in das Menue ein. Dies ist der
    haeufigste Eintrag.

\[exit] (Bezeichnung)
:   Beendet fluxbox.

\[include] (Datei oder Verzeichnis)
:   Parst die angegebene Datei Der Dateiname kann eine volle Pfadangabe zu einer
    Datei oder nur eine Pfadangabe sein. Wenn keine Datei sondern ein
    Verzeichnis angegeben wird werden saemtliche Dateien darin verarbeitet.

\[nop] (Bezeichnung)
:   Fuegt einen Dummy ein der keine Funktion hat. Kann verwendet werden um das
    Menue in Bloecken zu gruppieren. Wenn keine Bezeichnung angegeben wird setzt
    fluxbox einfach eine Leerzeile im Menue.

\[separator]
:   Fuegt eine Trennlinie in das Menue ein.

\[style] (Bezeichnung) \\{Dateiname\\}
:   Fuegt ein Farbschema als Menueeintrag hinzu

\[stylesdir] (Bezeichnung) \\{Verzeichnis\\}
:   Erstellt ein Untermenue mit dem Namen des angegebenen Bezeichners und listet
    in diesem alle enhaltenen Dateien, die im angegebenen Verzeichnis gefunden
    werden, als Farbschemata auf.

\[stylesmenu] (Verzeichnis)
:   Liest alle Dateien in dem Verzeichnis und listet sie als Farbschemata auf,
    die ausgewaehlt werden koennen.

\[submenu] (Bezeichnung) \\{menuetitel\\}
:   Erstellt ein neues Untermenue. Die Angabe eines Menuetitels ist hierbei
    nicht zwingend. Verschachtelung ist moeglich, die Untermenues sind in der
    Tiefe nicht beschraenkt.

\[reconfig] (Bezeichnung)
:   Erstellt einen Menueeintrag, der die Konfigurationsdateien und das
    Farbschema neu einliest. Sehr praktisch wenn man ein Farbschema editiert und
    fluxbox nicht immer neu starten will.

\[restart] (Bezeichnung) \\{Befehl\\}
:   Erstellt einen Menuepunkt der fluxbox neu startet oder, wenn ein Befehl
    angegeben, ist fluxbox beendet und den Befehl ausfuehrt. (Zum Beispiel um zu
    einem anderen Fenstermanager zu wechseln)

\[config] (Bezeichnung)
:   Fuegt das fluxbox Konfigurationsuntermenue hinzu

\[wallpapermenu] (Verzeichnis) \\{Befehl\\}
:   Listet alle (Bild)Dateien in dem angegebenen Verzeichnis als Menueintraege
    auf. Der Befehl wird benutzt um das Bild als Hintergrund zu setzen. Wenn
    kein Befehl angegeben wird nutzt fluxbox fbsetbg(1)

\[wallpapers] (label)
:   Synonym für wallpapermenu.

\[workspaces] (Bezeichnung)
:   Fuegt das Arbeitsflaechenmenue zum Menue hinzu, praktisch fuer Leute die das
    Arbeitsflaechenmenue nicht so aufrufen koennen. (Zweitastenmaus ohne
    Emulation des dritten Knopfes)

Alle Zeilen die mit # oder ! beginnen werden von fluxbox als Kommentar gesehen
und ignoriert. Sonderzeichen koennen mit \\ escaped werden.

Ein Menue koennte zum Beispiel so aussehen:

```
# fluxbox menu file
[begin] (fluxbox)
    [exec] (rxvt) {rxvt -ls} </usr/X11R6/share/icons/terminal.xpm>
    [exec] (netscape) {netscape -install}
    [exec] (The GIMP) {gimp}
    [exec] (XV) {xv}
    [exec] (Vim) {rxvt -geometry 132x60 -name VIM -e screen vim}
    [exec] (Mutt) {rxvt -name mutt -e mutt}
    [submenu] (mozilla)
        [exec] (browser) {mozilla -browser}
        [exec] (news) {mozilla -news}
        [exec] (mail) {mozilla -mail}
        [exec] (edit) {mozilla -edit}
        [exec] (compose) {mozilla -compose}
    [end]
    [submenu] (Window Manager)
        [exec] (Edit Menus) {nedit ~/.fluxbox/menu}
        [submenu] (Style) {Which Style?}
            [stylesdir] (~/.fluxbox/styles)
            [stylesmenu] (fluxbox Styles) {@pkgdatadir@/styles}
        [end]
        [config] (Config Options)
        [reconfig] (Reconfigure)
        [restart] (Restart)
    [end]
    [exit] (Log Out)
[end]
```

# TOOLBAR

Die Toolbar ist ein Platzhalter fuer diverse Werkzeuge, wie zum Beispiel eine
Uhr, die Anzeige der aktuellen Arbeitsflaeche, ein Systemabschnitt oder die
Iconbar, welche von fluxbox verwaltete Fenster anzeigt. Ihr aussehen kann in dem
Farbschema konfiguriert werden.

Die einzelnen Werkzeuge koennen in der init Datei ein/ausgeschaltet werden.
Zudem kann so ihre Platzierung festgelegt werden. Zustaendig dafuer ist die
Zeile

```
session.screen0.Toolbar.tools
```

Die Anzahl und Reihenfolge der Werkzeuge ist frei waehlbar, einzelne muessen mit
einem Komma (,) getrennt werden. Beispiel:

```
session.screen0.Toolbar.tools: workspacename, systemtray, iconbar, clock
```

Als Werkzeuge stehen zur Auswahl:

- **clock**: Zeigt die Uhrzeit und je nach Konfiguration das Datum an, das
  Format wird in der init Datei festgelegt und entspricht dem von "man
  strtftime"

- **iconbar**: Zeigt die von fluxbox verwalteten Fenster an. Je nach Einstellung
  alle Fenster, nur minimierte Fenster oder nur die Fenster der aktuellen
  Arbeitsflaeche.

- **systemtray**: Der Systemabschnitt, einige Applikationen koennen sich in die
  Systemtray minimieren. Bekannt dafuer sind InstantMessenger wie Gaim/Kopete,
  Audioplayer wie amaroK oder zum Beispiel Lautstaerkeregler.

- **workspacename**: Zeigt den Namen der aktuellen Arbeitsflaeche an

- **prevworkspace**: Zeigt einen Knopf mit einem Pfeil an. Bei Klick wird auf
  die vorige Arbeitsflaeche umgeschaltet.

- **nextworkspace**: Zeigt einen Knopf mit einem Pfeil an. Bei Klick wird auf
  die naechste Arbeitsflaeche umgeschaltet.

- **prevwindow**: Zeigt einen Knopf mit einem Pfeil an. Bei Klick wird das
  letzte sichtbare Fenster fokussiert.

- **nextwindow**: Zeigt einen Knopf mit einem Pfeil an. Bei Klick wird das
  naechste sichtbare Fenster fokussiert.

Alle anderen Dinge koennen auf zwei Arten konfiguriert werden: mit einem
Texteditor kann die init Datei manuell bearbeitet werden. Komfortabler ist das
Toolbarmenue, welches mit einem Rechtsklick auf die Toolbar aufgerufen werden
kann.

## Konfiguration ueber das Toolbarmenue

Alle aenderungen werden von fluxbox sofort uebernommen, bis auf die
Transparenzeinstellungen welche einen Neustart von fluxbox erfordern: (Die
Eintraege stehen jeweils uebersetzt und als englisches Original, zudem ist die
passende Zeile in der init Datei angegeben)

- **Sichtbar / Visible**: Macht die Toolbar sichtbar/unsichtbar.

```
session.screen0.Toolbar.visible: <boolean>
```

- **Automatisch Ausblenden / Auto hide**: Die Toolbar wird nach der angegebenen
  Verzoegerung ausgeblendet wenn der Mauszeiger nicht mehr auf ihr ruht. Ein
  Bewegen des Mauszeigers auf dem Rand der Toolbar blendet sie wieder ein.

```
session.screen0.Toolbar.autoHide: <boolean>
session.autoRaiseDelay: <int>
```

- **Toolbar Laenge / Toolbar width percentage**: Gibt die Breite der Toolbar im
  Verhaeltnis zum Bildschirm an. Ein Linksklick verkleinert den Wert, ein
  Rechtsklick erhoeht ihn. Alternativ kann das Mausrad benutzt werden.

```
session.screen0.Toolbar.widthPercent: <int>
```

- **von maximierten Fenstern verdecken / Maximize Over**: Ermoeglicht das
  vollstaendige ueberdecken der Toolbar durch ein maximiertes Fenster.
  Vollstaendiges Maximieren im Konfigurationsmenue ueberschreibt diese Option.

```
session.screen0.Toolbar.maxOver: <boolean>
session.screen0.fullMaximization: <boolean>
```

- **Ebene / Layer**: Die Toolbar wird auf die angegebene Ebene gesetzt. Somit
  kann sie auf Wunsch alle Fenster ueberdecken.

```
session.screen0.Toolbar.layer: <layer>
```

- **Platzierung / Placement**: Platziert die Toolbar an einem Bildschirmrand,
  entweder zentriert oder an einer Ecke ausgerichtet.

```
session.screen0.Toolbar.placement: <direction>
```

- **Transparenz / Alpha**: Definiert wie durchsichtig die Toolbar sein soll. Bei
  einem Wert von 0 ist sie unsichtbar, bei einem Wert von 255 gar nicht
  transparent. Text ist niemals transparent.

```
session.screen0.Toolbar.alpha: <int>
```

- **Symbolleistenmodus / Iconbar Mode**:

```
Gibt an welche Fenster in der Symbolleiste angezeigt werden:

Keine / None:
    Zeigt gar keine
Symbole / Icons:
    Zeigt die minimierten Fenster aller Arbeitsflaechen
Keine Symbole / NoIcons:
    Zeigt die nicht minimierten Fenster aller Arbeitsflaechen
Arbeitsflaeche: Symbole / WorkspaceIcons:
    Zeigt alle minimierten Fenster der aktuellen Arbeitsflaeche
Arbeitsflaeche: Keine Symbole / WorkspaceNoIcons:
    Zeigt alle nicht minimierten Fenster der aktuellen Arbeitsflaeche
    (iconified)
Arbeitsflaeche / Workspace:
    Zeigt alle Fenster der aktuellen Arbeitsflaeche
Alle Fenster / All Windows:
    Zeigt alle Fenster aller Arbeitsflaechen

session.screen0.iconbar.mode: <mode>
```

- **Ausrichtung**:

```
Links / Left:
    Alle Fenstereintraege werden linksbuendig angezeigt
Relativ / Relative:
    Die Fenstereintraege werden so breit gezeigt, dass die Iconbar voll ist
Rechts / Right:
    Alle Fenstereintraege werden rechtsbuendig angezeigt

session.screen0.iconbar.alignment: <alignment>
session.screen0.iconbar.iconWidth: <int>
```

- **Programm-Icons anzeigen / Show Pictures**: Wenn diese Einstellung aktiv ist
  werden die Icons (in diesem Fall Bilder) neben dem Programmnamen angezeigt.

```
session.screen0.iconbar.usePixmap: <boolean>
```

- **Zeitformat / Clock**: Ermoeglicht eine Umstellung vom 12 zum 24 Stunden
  Format

- **Uhrformat bearbeiten / Edit Clock Format**: Ein kleines Fenster zum
  Bearbeiten des Uhrformates wird angezeigt. Die Formatierung ist wie in man
  strftime beschrieben.

```
session.screen0.strftimeFormat: <format>
```

# RESSOURCEN

Ueblicherweise wird die ~/.fluxbox/init Datei von fluxbox erstellt und
verwaltet. Fast alle Einstellungen koennen ueber das Konfigurationsmenue
vorgenommen werden. Wenn die Datei von Hand editiert wird muss fluxbox neu
gestartet werden damit aenderungen uebernommen werden.

Wenn fluxbox auf mehreren Bildschirmen laeuft muss screen0 je nach dem angepasst
werden. Einstellungen koennen fuer jeden Bildschirm einzeln vorgenommen werden.

Folgende Optionen koennen in der Init Datei angepasst werden:

```

Transparenz (alpha)

session.screen0.menu.alpha: <integer>
session.screen0.slit.alpha: <integer>
session.screen0.Toolbar.alpha: <integer>
session.screen0.window.focus.alpha: <integer>
session.screen0.window.unfocus.alpha: <integer>
    Mit diesen Zeilen kann die Transparenz der einzelnen
    fluxboxkomponenten angepasst werden. Der Wert ist dabei
    eine Ganzzahl zwischen 0 und 255, wobei 0 vollstaendig
    transparent und 255 deaktivierte Transparenz bedeutet.
    Standardwert: 255

Automatisches Ausblenden (autohide)

session.screen0.slit.autoHide: <boolean>
session.screen0.Toolbar.autoHide: <boolean>
    Mit diesen Einstellungen kann man bewirken, dass
    Toolbar oder slit bei Nichtgebrauch automatisch ausgeblendet werden.
    Der Wert ist dabei true (aktiviert) oder false (staendig sichtbar)
    Standardwert: false

Mausrad (wheeling)

session.screen0.desktopwheeling: <boolean>
    Sind diese Einstellungen aktiviert (true) kann mit dem
    Mausrad zwischen den Arbeitsflaechen umgeschaltet werden
    wenn sich die Maus ueber einem freien Desktopbereich befindet.
    Standardwert: true

Ebenen (layer)

session.screen0.slit.layer: <layer>
session.screen0.Toolbar.layer: <layer>
    Ebene auf der sich Slit und Toolbar befinden
    Standardwert: Desktop

onTop Einstellungen

session.screen0.slit.onTop: <boolean>
session.screen0.Toolbar.onTop: <boolean>
     Werden diese Einstellungen aktiviert befinden sich
     Toolbar/Slit immer oberhalb aller anderer Fenster
     Standardwert: False

Standort (placement)

session.screen0.slit.placement: <placement>
session.screen0.Toolbar.placement: <placement>
    Standort von Toolbar und Slit. Moegliche Optionen sind:
    -   BottomCenter    Unten zentriert
    -   BottomLeft      Unten links
    -   BottomRight     Unten rechts
    -   LeftCenter      Links zentriert
    -   RightCenter     Rechts zentriert
    -   TopCenter       Oben zentriert
    -   TopLeft         Oben links
    -   TopRight        Oben rechts

maxOver

session.screen0.slit.maxOver: <boolean>
session.screen0.Toolbar.maxOver: <boolean>
    Sind diese Einstellungen aktiviert ueberdecken
    maximierte Fenster die Toolbar/den Slit.
    Standardwert: false

Toolbar

session.screen0.Toolbar.height: <integer>
    Hier kann die Hoehe der Toolbar eingestellt werden.
    Wird sie auf 0 gesetzt bestimmt der verwendete
    Stil wie hoch sie ist
    Standardwert: 0

session.screen0.Toolbar.visible: <boolean>
    Wird diese Option deaktiviert (false) ist die
    Toolbar komplett ausgeblendet
    Standardwert: true

session.screen0.Toolbar.widthPercent: <integer>
    Die Breite der Toolbar, angegeben in Prozent der Bildschirmbreite
    Standardwert: 100

session.screen0.Toolbar.tools: <tools>
    Definiert welche Werkzeuge die Toolbar zur Verfuegung stellen soll.
    Mehr dazu steht im Abschnitt Toolbar in der manpage.
    Moegliche Auswahl:
    -   clock   (Uhr)
    -   iconbar  (Fensterleiste)
    -   nextwindow  (Naechstes Fenster)
    -   prevwindow  (Vorheriges Fenster)
    -   nextworkspace  (Naechste Arbeitsflaeche)
    -   prevworkspace (Vorherige Arbeitsflaeche)
    -   systemtray  (Systemabschnitt)
    -   workspacename  (Name der Arbeitsflaeche)

session.screen0.slit.onhead: <integer>
session.screen0.Toolbar.onhead: <integer>
    Bestimmt bei Systemen mit mehreren Monitoren auf welchem
    sich die Toolbar/der Slit befinden
    Standardwert: 0

session.screen0.slit.direction: <alignment>
    Ausrichtung des Slits, Horizontal oder Vertikal

Iconbar

session.screen0.iconbar.mode: <mode>
    Welche Fenster sollen in der Fensterleiste angezeigt werden?
    -   All Windows  (alle)
    -   Icons  (minimierte)
    -   None  (keine)
    -   Workspace  (alle der aktuellen Arbeitsflaeche)
    -   WorkspaceIcons  (alle minimierten der aktuellen Arbeitsflaeche)

session.screen0.iconbar.usePixmap: <boolean>
    Sollen Icons in der Fensterleiste angezeigt werden?
    Ja (true) oder nein (false)
    Standardwert: true

session.screen0.iconbar.iconTextPadding: <integer>
session.screen0.iconbar.deiconifyMode: Current
session.screen0.iconbar.wheelMode: Screen
session.screen0.iconbar.alignment: <position>
    Anordnung der Eintraege in der Fensterleiste
    Zur Auswahl stehen:
    -   Left: Feste Breite, linksbuendig
    -   Relative: flexible Breite
    -   Right: Feste Breite, rechtsbuendig
    Standardwert: Relative

Reiter (tabs)

session.screen0.tab.alignment: Left
    Anordnung der Reiter (tabs)

session.screen0.tab.height: 16
    Hoehe der Reiter (tabs)

session.screen0.tab.placement: <position>
        Platzierung der Reiter (tabs)
        moeglich ist:
        -       TopLeft
        -       LeftTop
        -       LeftBottom
        -       BottomLeft
        -       TopRight
        -       RightTop
        -       RightBottom
        -       BottomRight

session.screen0.tab.rotatevertical: True
session.screen0.tab.width: 64
    Breite der Reiter (tabs)

Magneteffekt

session.screen0.edgeSnapThreshold: <integer>
    Magneteffekt, damit Fenster sich an anderen oder an
    den Seitenraendern festkleben. Die Zahl gibt den Abstand
    an ab dem dieser Effekt aktiviert wird.
    Standardwert: 10

session.screen0.edgeResizeSnapThreshold: <integer>
    Magneteffekt, damit Fensterecken sich an anderen Fenstern oder an den
    Seitenraendern festkleben, wenn man die Groesse eraendert. Die Zahl gibt
    den Abstand an ab dem dieser Effekt aktiviert wird.
    Standardwert: 0

Diverses

session.screen0.followModel: Ignore
session.screen0.rowPlacementDirection: LeftToRight
session.screen0.colPlacementDirection: TopToBottom
    Konfiguriert das Vehalten der Fensterplatzierung

session.screen0.resizeMode: Bottom
    Konfiguriert die Art der Fenstervergroesserung

session.screen0.focusModel: ClickToFocus
    Setzt das Fokusmodell

session.screen0.autoRaise: <boolean>
session.screen0.clickRaises: <boolean>
    Konfiguriert das Verhalten beim Anheben von Fenstern

session.screen0.workspacewarping: <boolean>
    Ist diese Option aktiviert koennen Fenster auf eine
    andere Arbeitsflaeche gezogen werden.
    Standardwert: true

session.screen0.showwindowposition: <boolean>
    Ist diese Option aktiviert wird beim Verschieben/Vergroessern
    eines Fensters die momentane Position/Groesse in Form
    von  x/y eingeblendet
    Standardwert: true

session.screen0.decorateTransient: <boolean>
session.screen0.workspaceNames: workspace1, workspaceN
    Standardwert: one, two, three, four

session.screen0.strftimeFormat: <date>
    Format der Uhr in der Toolbar. Naeheres dazu in der manpage von strftime(3)
    Standardwert: %I:%M %p

session.screen0.windowPlacement: <Strategie>
    Diese Option gibt an wie fluxbox neue Fenster automatisch platzieren soll
    RowSmartPlacement reiht die Fenster ueberlappend auf,
    ColSmartPlacement reiht sie ohne Ueberlappung nebeneinander,
    CascadePlacement setzt es unter den Fenstertitel des letzten Fensters,
    UnderMousePlacement setzt sie unter die aktuelle Mausposition
    Standardwert: RowSmartPlacement

session.screen0.rowPlacementDirection: LeftToRight|RightToLeft
session.screen0.colPlacementDirection: TopToBottom|BottomToTop
    Setzt die Richtung in der fluxbox neue Fenster bei
    RowSmartPlacement respektive ColSmartPlacement setzen soll.

session.screen0.workspaces: <integer>
    Anzahl Arbeitsflaechen
    Standardwert: 4

session.appsFile: <Pfad>
session.groupFile: <Pfad>
session.keyFile: <Pfad>
session.menuFile: <Pfad>
session.slitlistFile: <Pfad>
session.styleFile: <Pfad>
    Standort der Konfigurationsdateien. Normalerweise werden
    die Dateien im ~/.fluxbox Verzeichnis abgelegt/verwendet

session.doubleClickInterval: <integer>
    Abstand (in Millisekunden) zwischen zwei Mausklicks damit
    diese noch als Doppelklick gewertet werden
    Standardwert: 250

session.forcePseudoTransparency: <boolean>
    Erzwingt Pseudotransparenz ueber echte Transparenz

session.opaqueMove: <boolean>
    Anzeigen des Inhalts beim Verschieben eines Fensters.
    Sollte auf langsamen Systemen deaktiviert (false) werden
    Standardwert: true

session.tabs: <boolean>
session.tabsAttachArea: Window
    Aktiviert/Deaktiviert Tabs und setzt sie
    innerhalb oder ausserhalb des Fensters

session.titlebar.left: Stick
session.titlebar.right: Minimize Maximize Close
    Welche Knoepfe sollen im Fenstertitel angezeigt werden,
    in welcher Reihenfolge und auf welcher Seite.
    Auswahl:
    Stick (Klebezustand)
    Menu (Fenstermenue)
    Shade (Auf/Abrollen)
    Minimize (Minimieren)
    Maximize (Maximieren)
    Close (Schliessen)
```

# TASTEN

Tastenkombinationen koennen in der Datei ~/.fluxbox/keys festgelegt werden. Das
Format der Eintraege ist wie folgt:

KeyMode &lt;Modtaste> &lt;Taste> :&lt;Befehl>

Dabei ist Mod1 die ALT Taste, Control ist Ctrl/Strg, Shift ist die Shifttaste
und Mod4 die Windowstaste. None als Modtaste bewirkt, dass der Befehl bei
direktem Druck auf &lt;Taste> ausgefuehrt wird.

Eine Liste der moeglichen Modtasten liefert _xmodmap -pm_. Diese Zeigt auch
welche Taste mit welchem Modifikator belegt ist.

Neu koennen auch Maustasten (Mouse1, Mouse2 etc.) belegt werden.

Eine keys Datei koennte so aussehen:

```
# fluxbox keys file.
OnDesktop Mouse1 :hideMenus
OnDesktop Mouse2 :workspaceMenu
OnDesktop Mouse3 :rootMenu
OnDesktop Mouse4 :nextWorkspace
OnDesktop Mouse5 :prevWorkspace
OnToolbar Mouse4 :nextWorkspace
OnToolbar Mouse5 :prevWorkspace

Mod1 Tab :NextWindow
Mod1 Shift Tab :PrevWindow
Mod1 F1 :Workspace 1
Mod1 F2 :Workspace 2
Mod1 F3 :Workspace 3
Mod1 F4 :Workspace 4
Mod1 F5 :Workspace 5
Mod1 F6 :Workspace 6
Mod1 F7 :Workspace 7
Mod1 F8 :Workspace 8
Mod1 F9 :Workspace 9
Mod4 b :PrevWorkspace
Mod4 c :Minimize
Mod4 r :ExecCommand rxvt
Mod4 v :NextWorkspace
Mod4 x :Close
Mod4 m :RootMenu
Control n Mod1 n :NextTab
```

Die letzte Zeile zeigt, dass auch Tastensketten wie zum Beispiel von Emacs
bekannt verwendet werden koennen

Wichtig zu wissen: Befehle sind case-insensitive Die Arbeitsflaechen beginnen
bei "1" Fuer diverse Befehle gibt es Synonyme. Der Abstand zwischen der letzten
Taste und dem ":" ist zwingend.

## Window-Manager-Befehle

- Restart &lt;argument> #Startet fluxbox neu
- Quit #Beendet fluxbox
- Exit #Beendet fluxbox
- Reconfigure #Liest die Konfiguration neu ein
- Reload Style #Laedt den verwendeten Stil neu
- SetStyle &lt;argument> #Schaltet zu dem gewaehlten Stil
- ExecCommand &lt;argument> #Fuehrt einen Befehl aus
- Exec &lt;argument> #Fuehrt einen Befehl aus

## Befehle fuer das fokussierte Fenster

- Fullscreen #Schaltet das Fenster auf Vollbild
- Minimize #Minimiert das Fenster
- MinimizeWindow #Minimiert das Fenster
- Iconify #Minimiert das Fenster
- Maximize #Maximiert das Fenster
- MaximizeWindow #Maximiert das Fenster
- MaximizeHorizontal #Maximiert das Fenster horizontal
- MaximizeVertical #Maximiert das Fenster vertikal
- ResizeTo &lt;breite> &lt;hoehe> #aendert die Fenstergroesse
- Resize &lt;delta-breite> &lt;delta-hoehe> #Siehe weiter unten
- ResizeHorizontal &lt;delta-breite> #Siehe weiter unten
- ResizeVertical &lt;delta-hoehe> #Siehe weiter unten
- MoveTo &lt;x> &lt;y> &lt;Ecke> #Siehe weiter unten
- Move &lt;delta-x> &lt;delta-y> #Siehe weiter unten
- MoveRight &lt;delta-x> #Siehe weiter unten
- MoveLeft &lt;delta-x> #Siehe weiter unten
- MoveUp &lt;delta-y> #Siehe weiter unten
- MoveDown &lt;delta-y> #Siehe weiter unten
- Raise #Bringt das Fenster in den Vordergrund
- RaiseLayer #Bringt das Fenster eine Ebene nach vorne
- Lower #Bringt das Fenster in den Hintergrund
- LowerLayer #Bringt das Fenster eine Ebene nach hinten
- Close #Schliesst das Fenster
- Shade #Schliesst das Fenster
- ShadeWindow #Rollt das Fenster auf/ab
- Stick #Schaltet den Klebezustand um
- StickWindow #Schaltet den Klebezustand um
- ToggleDecor #Deaktiviert den Fensterrahmen
- SendToWorkspace &lt;Arbeitsflaeche> #Verschiebt das Fenster auf Arbeitsflaeche
- SendToNextWorkspace &lt;nummer> #Verschiebt das Fenster auf Flaeche + Nummer
- SendToPrevWorkspace &lt;number> #Verschiebt das Fenster auf Flaeche - Nummer
- TakeToWorkspace &lt;num> #Zeigt die neue Arbeitsfläche gleich an
- KillWindow #Forciert das Schliessen des Fensters (kill)
- NextTab #Schaltet zum naechsten Reiter um
- PrevTab #Schaltet zum vorherigen Reiter um
- MoveTabLeft #Verschiebt das Fenster nach links
- MoveTabRight #Verschiebt das Fenster nach rechts
- DetachClient #Loest das Fenster von einer Gruppe
- SetHead &lt;int> #Verschiebt das Fenster auf Bildschirm &lt;int>

## Befehle fuer die Arbeitsflaeche

- NextWorkspace #Schaltet zur naechsten Arbeitsflaeche
- PrevWorkspace #Schaltet zur vorherigen Arbeitsflaeche
- RightWorkspace &lt;anzahl> #Schaltet um "anzahl" nach rechts
- LeftWorkspace &lt;anzahl> #Schaltet um "anzahl" nach links
- Workspace &lt;n> #Schaltet zur Arbeitsflaeche n
- NextWindow &lt;bitmask> #siehe weiter unten
- PrevWindow &lt;bitmask> #siehe weiter unten
- ArrangeWindows #Ordnet die Fenster nebeneinander an
- ShowDesktop #Minimiert alle Fenster der Arbeitsflaeche
- RootMenu #Zeigt das fluxboxmenu an
- WorkspaceMenu #Zeigt das Arbeitsflaechenmenu an
- WindowMenu #Zeigt das Fenstermenue an
- SetWorkspaceName &lt;name> #Bennennt die aktuelle Arbeitslaeche um
- ShowDesktop #Minimiert alle Fenster
- Deiconify all|allworkspace|last|lastworkspace current|origin|originquiet
- FocusUp #Fokussiert das noerdlich liegende Fenster
- FocusDown #Fokussiert das suedlich liegende Fenster
- FocusLeft #Fokussiert das westlich liegende Fenster
- FocusRight #Fokussiert das oestlich liegende Fenster

## Spezielle Befehle

- MacroCmd #Befehlsreihen, MacroCmd \\{command1\\} \\{command2\\}...
- ReloadStyle #Der Stil wird neu geladen
- SetResourceValue &lt;resourcename> &lt;resource> wert
- BindKey &lt;key>&lt;value>: &lt;action> #Weist eine Taste einem Befehl zu

## Diverses

- Exec: fluxbox nutzt /bin/sh um Befehle auszuefuehren. Will heissen, dass man
  Umgebungsvariablen nutzen kann. :Exec $XTERM Sartet zum Beispiel das der
  Variable $XTERM zugewiesene Terminal.

- TakeToWorkspace: Sendet das Fenster an eine bestimmte Arbeitsflaeche und
  schaltet anschliessend auch zu dieser um.

- TakeToNextWorkspace &lt;offset>: Sendet das Fenster an die aktuelle
  Arbeitsflaeche + Offset und schaltet zu ebendieser um.

- PrevWindow/NextWindow braucht eine Zahl als Parameter: 0 oder nichts =
  aktuelles / Standardverhalten 1 = Nur ein Tab pro Gruppe 2 = Keine klebenden
  Fenster 4 = Keine aufgerollten Fenster 8 = Lineares Umschalten zwischen allen
  Fenstern 16 = Keine minimierten Fenster

```
Diese Optionen koennen miteinander kombiniert werden,
dazu muss man nur die entsprechenden Zahlen addieren
und das Ergebnis als Parameter nehmen.
```

- KeyMode ermoeglicht es verschiedene Gruppen von Tastenzuweisungen zu haben,
  die nicht alle gleichzeitig aktiv sind. Zum Beispiel kann man per _KeyMode
  Xnest_ zum XNest Modus wechseln, bei dem alle Tastenzuweisungen, die nicht mit
  Xnest: beginnen, deaktiviert sind. &lt;return key sequence> schaltet auf den
  Standardmodus.

- Der Delta-Wert entspricht der Differenz zischen dem aktuellen und dem
  gewuenschten Wert. Nehmen wir an ein Fenster ist 100 Pixel breit

```
Mod1 r :ResizeHorizontal 10
```

wuerde das Fenster auf 110 Pixel vergroessern,

```
Mod1 R :ResizeHorizontal -10
```

verkleinert es um 10, also auf 90 Pixel.

- MacroCmd:

```
Mod1 r :MacroCmd {Befehl1} {Befehl2}
```

```
Ermoeglicht das serielle ausfuehren mehrerer Befehle.
```

- ToggleCmd:

```
Mod1 t :ToggleCmd {command1} {command2}
```

```
Wechselt zwischen den Kommandos bei jedem Tastendruck
```

- SetAlpha \[\[+-]&lt;int> \[\[+-]&lt;int>]]: Beinflusst nur das aktuelle
  Fenster. Die Parameter sind:
- keine: Standard wiederherstellen
- Eine Zahl: Setzt den Wert fuer fokussierte und unfokussierte Fenster
- zwei Zahlen: erste fuer fokussierte, zweite fuer unfokussierte Fenster

# EBENEN

Ebenen beinflussen die Fensterreihenfolge, ergo welche Fenster ueber welchen
stehen. Eine Anwendung auf einer hoeheren Ebene liegt immer ueber einer
Anwendung auf einer tieferen Ebene und ueberdeckt diese, selbst wenn die hintere
den Fokus hat.

Es gibt zwei Moeglichkeiten die Ebene einer Anwendung festzulegen: Entweder
ueber das Fenstermenue, welches 6 Ebenen zur Auswahl bietet:

- 2 - ueber Dock
- 4 - Dock
- 6 - Oben
- 8 - Normal
- 10 - Unten
- 12 - Desktop

Die andere Moeglichkeit ist die apps Datei, die weiter unten im Abschnitt
ANWENDUNGEN beschrieben wird.

# FOKUS

Das Fokusmodell definiert wie ein Fenster den Fokus bekommen kann. (Will
heissen: wie es das aktive Fenster, welches Maus und Tastatureingaben
entgegennimmt, wird) Das Fokusmodell kann im Konfigurationsmenue, welches sich
im Root Menue befindet, ausgewaehlt werden.

Zur Auswahl stehen 4 Optionen, von den oberen beiden und von den unteren beiden
sollte jeweils eine gewaehlt werden.

- **Click To Focus**: Mausklick fokussiert ein Fenster
- **Mouse Focus**: Ein Fenster wird fokussiert wenn sich die Maus darueber
  befindet
- **ClickTabFocus**: Mausklick fokussiert ein Reiter (Tab)
- **MouseTabFocus**: Der Reiter unter der Maus wird fokussiert

Die letzte Option automatisches Hervorheben bewirkt, dass ein neu fokussiertes
Fenster ueber die anderen Fenster auf der selben Ebene gehoben wird.

# REITER OPTIONEN

In dem Teil des Konfigurationsmenues koennen die Reiter (Tabs) konfiguriert
werden. Er besteht aus 3 Optionen:

- **Platzierung / Placement**: Gibt an wo sich die externen Reiter am Fenster
  befinden:

```
Oben Links / Top Left
Oben Rechts / Top Right
Links Oben / Left Top
Rechts Oben / Right Top
Links Unten / Left Bottom
Rechts Unten / Right Bottom
Unten Links / Bottom Left
Unten Rechts / Bottom Right
```

- **Tabs in der Titelleiste / Tabs in Titlebar**: Diese Option platziert die
  Tabs im Fenstertitel anstelle von aussen am Fenster.

- **von maximierten Fenstern verdecken / Maximize Over**: Wenn diese Option
  eingeschaltet wird werden externe Tabs beim Maximieren von Fenstern nicht
  beachtet.

- **Breite fuer externe Tabs / External Tab Width**: Die Breite der externen
  Tabs in Pixel

# FARBSCHEMATA

Das Aussehen von fluxbox, also die Schriftart, die Fensterdekoration inklusive
Fenstertitel, Rahmen, Knoepfe, Menuefarbe, kann bis ins Detail angepasst werden.
Dafuer zustaendig sind Farbschemata, eigentlich ganz normale Textdateien die
gewisse Informationen beinhalten. Naeheres dazu steht in der separaten Anleitung
fluxstyle(1)

# STYLE OVERLAY

Zusaetzlich zu dem Farbschema gibt es noch das Overlay, welches in der init
Datei mit session.screen0.styleOverlay (standard: ~/.fluxbox/overlay )
festgelegt ist. Darin koennen diverse Konfigurationen des Aussehens von fluxbox
so gesetzt werden, dass sie die Einstellungen in dem verwendeten Farbschema
ueberschreiben. Mehr dazu steht auch in fluxstyle(1).

# ANWENDUNGEN

fluxbox kann diverse Fenstereinstellungen dauerhaft speichern. Dazu wird die
apps Datei benutzt. Diese kann entweder von Hand angepasst werden oder man fuegt
die Eintraege ueber das Fenstermenue der entsprechenden Anwendung hinzu.

Das Format fuer Eintraege in der apps Datei sieht wie folgt aus:

```
[app] (Name der Anwendung)
        [Einstellung1]  /{Wert1/}
        [Einstellung2]  /{Wert2/}
        ...
[end]
```

Der Name kann dabei ein String oder ein regulaerer Ausdruck (RegExp) sein. Dabei
koennen diverse Dinge als Name verwendet werden, unter anderem der im
Fenstertitel erscheinende Name oder auch die "Rolle" des Fensters. Diese Werte
koennen sehr gut mit dem Programm xprop ausgelesen werden.

**Ein paar Beispiele**

```
# Ein Standard XTerm ohne speziell gesetzten Titel:
[app] (xterm)
    ... Einstellungen ...
[end]

# Ein XTerm mit speziell gesetztem Titel: (xterm -name myshell)
[app] (myshell)
    ... Einstellungen ...
[end]

# Ein beliebiges Firefox Fenster
[app] (class=Firefox-bin) {1}
    ... Einstellungen ...
[end]

# Die Kontaktliste von GAIM (allerdings nicht das Chatfenster)
[app] (role=buddy_list)
    ... Einstellungen ...
[end]

#Ein RDesktop Fenster zu einem bestimmten Host:
[app] (title=rdesktop - hostname.*)
    ... Einstellungen ...
[end]
```

**Einstellungen**

Folgende Einstellungen koennen pro \[app] Eintrag gemacht werden: (Die
Bezeichnung ist dabei in eckigen, der wert in geschweiften Klammern zu
schreiben)

- \[Workspace] /{0-N/} oeffnet die Anwendung auf der angegeben Arbeitsflaeche.
  Die Arbeitsflaechen werden von 0 hochgezaehlt.
- \[Dimensions] /{Width Height/}: Setzt die Groesse einer Anwendung (Breite
  Hoehe)
- \[Position] (refspot)) /{X Y/}: Position der Anwendung, relativ zu: +
- WINCENTER Fenstermitte
- CENTER Bildschirmmitte
- UPPERLEFT Obere linke Ecke
- UPPERRIGHT Obere rechte Ecke
- LOWERLEFT Untere linke Ecke
- LOWERRIGHT Untere rechte Ecke +

```
Wird kein Referenzpunkt angegeben geht fluxbox
von der linken oberen Ecke aus.
```

- \[Layer] Ebene auf der die Anwendung gestartet wird. (in Klammern die
  Originalnamen): +
- 2 - ueber Dock (AboveDock)
- 4 - Dock
- 6 - Oben (Top)
- 8 - Normal
- 10 - Unten (Bottom)
- 12 - Desktop +

- \[Shaded] Soll das Fenster aufgerollt gestartet werden

- \[Tab] Ist das Fenster tabbar

- \[IconHidden] Soll das Fenster in der Fensterleiste gezeigt werden

- \[FocusHidden] Soll das Fenster von Prev/NextWindow ausgenommen werden

- \[Hidden] Aktiviert sowohl \[IconHidden] als auch \[FocusHidden]

- \[Deco] /{NONE|NORMAL|TOOL|TINY|BORDER|TAB/} Definiert aktive Fensterdekos +
- NORMAL - Standarddekoration
- NONE - Ohne Dekoration (Ohne Fenstertitel, ohne Rahmen)
- BORDER - Nur einen Fensterrahmen aber ohne Titel
- TINY - Fenstertitel nur mit Minimieren-Knopf
- TOOL - Nur ein Fenstertitel
- TAB - Wie NONE, allerdings werden externe Reiter (tabs) angezeigt +

```
Eine Bitmask kann fuer die Einstellung verwendet werden, die bits sind
(von "1" bis 1<<10): Fenstertitel, handle/grips, Rahmen, minimieren,
maximieren, schliessen, Menue aktiviert, Klebezustandsknopf, Aufrollknopf,
Reiter aktiviert, Fokus aktiviert.
```

- \[Sticky] Wird das Fenster auf allen Arbeitsflaechen angezeigt

- \[Close] Sollen die Einstellungen beim Schliessen gespeichert werden

- \[Alpha] {int \[int]} Setzt die Transparenz fuer das Fenster

Fenster koennen mit Hilfe der Apps Datei gruppiert werden:

```
[app] (Eigenschaft=expr) ... {number}
```

Eigenschaften koennen sein:

o name - Fenstername (erstes WM\_CLASS Feld) o class - Fensterklasse (zweites
WM\_CLASS Feld) o title - Fenstertitel ( WM\_NAME Wert) o role - Fensterrolle
(WM\_WINDOW\_ROLE Wert)

Standardmaessig wird als Eigenschaft der Fenstername angenommen. Diese
Informationen kann man mit hilfe von xprop(1) bekommen.

Die apps Datei kann auch als Autostart verwendet werden, allerdings ist dies
noch nicht direkt ueber das Menue konfigurierbar und die startup Datei sollte
ausreichen.

Es folgt ein kleines Beispiel einer solchen Datei:

```
[startup] {xterm}
# Betrifft alle Term Fenster, bis zu zwei Instanzen
[app] (.*[tT]erm) {2}
# Betrifft alle Fenster mit *gaim* im Titel
[app] (title=.*gaim.*)
[app] (kate)
    [Dimensions]  {1022 747}
    [Position]    (WINCENTER) {0 0}
    [Close]       {yes}
[end]
[app] (konqueror)
    [Workspace]   {1}
    [Dimensions]  {1006 749}
    [Position]    {16 0}
    [Jump]        {yes}
[end]
# Alle Aterms ohne Fensterdekorationen
[app] (aterm)
    [Deco]        {NONE}
[end]
# Eine Gruppe mit GIMP Dock und Toolbox
# wir auf die vierte Ebene gesetzt
[group]
  [app] (gimp) (role=gimp-dock)
  [app] (gimp) (role=gimp-toolbox)
    [Layer] {4}
[end]
```

# DER SLIT

Der Slit ist ein Platz an dem sich diverse Applikationen wie zum Beispiel die BB
Tools oder gkrellm andocken koennen.

Anwendungen im Slit haben keinen Rahmen, keine Dekoration, sind auf allen
Arbeitsflaechen sichtbar und werden nicht wie normale Fenster behandelt.

Viele Anwendungen nutzen die -w Option um in den Slit verschoben zu werden.
Beispiele sind (aus einer xinitrc):

```
bbmail -w &
bbpager -w &
wmdrawer &
exec fluxbox
```

Die Slitfunktionalitaet wird standardmaessig in fluxbox einkompiliert, kann aber
entfernt werden. fluxbox -i gibt dabei aus ob sie einkompiliert wurde oder
nicht.

# Slit Menue

Bei einem Rechtsklick auf den Rahmen des Slits oeffnet sich das Slitmenue,
welches folgende Konfigurationsmoeglichkeiten bietet:

- **Platzierung / Placement**: Legt fest wo sich der Slit befindet.

- **Ebene / Layer**: Legt fest auf welcher Ebene sich der Slit befindet.

- **Automatisches Ausblenden / Auto hide**: Genau gleich wie das automatische
  Ausblenden der Toolbar, der Slit wird ausgeblendet wenn sich die Maus eine
  gewisse Zeit nicht mehr darueber befindet.

- **von maximierten Fenstern verdecken / Maximize over**: Wenn diese Option
  eingeschaltet ist werden maximierte Fenster ueber/unter den Slit gelegt.
  Ansonsten wird das Fenster nur bis zum Slit maximiert.

- **Transparenz / Alpha**: Mit dieser Einstellung kann die Transparenz des Slits
  (achtung: nur des Slits, nicht der Anwendungen darin) festgelegt werden.

- **Ausrichtung / Slit direction**: Ausrichtung des Slits. Horizontal oder
  Vertikal.

- **Clients**: Mit diesem Untermenue koennen die einzelnen Applikationen im Slit
  geordnet oder ausgeblendet werden. Die Einstellungen werden in der Datei
  slitlist gespeichert.

# Slitlist

In der Datei slitlist speichert fluxbox die Reihenfolge der Applikationen in dem
Slit.

Diese Datei kann bei Bedarf von Hand editiert werden, sie ist eine einfache
Liste der Fensternamen. Die Datei sollte nicht editiert werden waehrend fluxbox
laeuft, ansonsten koennten aenderungen verlorengehen.

In der init Datei kann auch eine andere Datei als slitlist angegeben werden:

```
session.session0.slitlistFile: <Dateiname>
```

# UMGEBUNGSVARIABLEN

HOME: fluxbox nutzt die HOME Variable um die .fluxbox/init Datei sowie
Verzeichnisse fuer Farbschemata zu finden

DISPLAY: Wenn auf der Kommandozeile keine andere Anzeige angegeben wird nutzt
fluxbox die in der Variable DISPLAY angegebene.

Andere Umgebungsvariablen koennen von Vorteil sein. Wenn zum Beispiel $TERM
gesetzt ist, dann ist diese kann diese Variable von fluxbox verwendet werden,
zum Beispiel mit einem Eintrag in die keys Datei:

```
Mod1 x ExecCommand :$TERM
```

Weiteres zu Umgebungsvariablen steht in der manpage der verwendeten Shell.

# SIGNALE

fluxbox reagiert auf folgende Signale:

- SIGHUP fluxbox laedt die Konfiguration
- SIGUSR1 Erzwingt ein neues Einlesen der Konfiguration
- SIGUSR2 Erzwingt ein neues Einlesen der Menuedatei

# AUTOR und DANKSAGUNGEN

fluxbox wurde geschrieben und wird gepflegt von Henrik Kinnunen &lt;fluxgen at
fluxbox org> Simon Bowden &lt;rathnor at fluxbox org> Mathias Gumz &lt;akira at
fluxbox org> Mark Tiefenbruck &lt;mark at fluxbox org>

Zudem tragen viele Leute weltweit mit Patches, Bugreports, Uebersetzungen oder
anderen Hilfestellungen zu dem Projekt bei.

Blackbox wurde geschrieben und verwaltet durch: Brad Hughes &lt;blackbox at alug
org> Jeff Raven &lt;jraven at psu edu>

Die offizielle fluxbox Webseite: http://www.fluxbox.org

Viele Farbschemata findet man unter:

- http://boxwhore.org
- http://themes.freshmeat.net/

Diese Anleitung wurde geschrieben von:

- Curt Micol &lt;asenchi at asenchi com> (>fluxbox-0.9.11)

- Tobias Klausmann &lt;klausman at users sourceforge net> (&lt;=fluxbox-0.9.11)
- Grubert &lt;grubert at users sourceforge net> (fluxbox)

- Matthew Hawkins &lt;matt at mh dropbear id au> (blackbox)
- Wilbert Berendsen &lt;wbsoft at xs4all nl> (blackbox)

Deutsche Uebersetzung der Anleitung:

- Christian (Fuchs) Loosli &lt;develop at fuchsnet ch>

# BUGS

Fehler in fluxbox koennen entweder im #fluxbox irc channel im irc.freenode.net
Netzwerk oder noch besser direkt auf http://sf.net/projects/fluxbox gemeldet
werden. Zudem gibt es mehrere Mailinglisten. Informationen dazu gibt es auf der
offiziellen Projektseite.

# SIEHE AUCH

bsetroot(1) fbsetbg(1) fbrun(1) fluxstyle(1)
