title: fluxbox-keys
section: 5
date: 2015-02-08
source: fluxbox
volume: Fluxbox Manual
author: Jim Ramsay

# NAME

fluxbox-keys - keyboard shortcuts configuration for fluxbox(1)

# SYNOPSIS

~/.fluxbox/keys

# SYNTAX

Variable parameters are shown in emphasis: _argument_

Optional parameters are shown in square brackets: \[_argument_]

All other characters shown are required verbatim. Whitespace is required where
shown, but it is fine to add more whitespace.

# DESCRIPTION

The keys file defines the keyboard shortcuts for _fluxbox(1)_.

You can customize fluxbox's key handling through the ~/.fluxbox/keys file. The
file consists of lines of the basic format:

**\[_modifiers_] _key_ :_command_ \[_arguments_ _..._]**

The space between the _key_ and the **:** before the _command_ is mandatory.

All modifiers and commands are case-insensitive. Some command arguments
(especially those that will be passed to the shell) are case-sensitive. Some key
names are case-sensitive.

Lines beginning with a _#_ or _!_ are considered comments and are unread by
fluxbox.

You will need to "reload" fluxbox after editing the keys file so it picks up
your change.

# MODIFIERS

You can get a list of possible modifiers by calling 'xmodmap -pm'. This also
shows you to which keys the modifiers are mapped, but the following modifiers
are most commonly used:

**Shift Control Mod1 Mod4**

where **Mod1** is the Alt key on the PC keyboard and **Mod4** is usually a key
branded with a familiar company logo.

There are also some special modifiers that refer to mouse button events:

**OnDesktop**
:   The mouse cursor is over the desktop (root window), and not any window.

**OnToolbar**
:   The mouse cursor is over the toolbar (which is normally at the bottom of
    the screen).

**OnSlit**
:   The mouse cursor is over the mystic slit (the thing that collects dock
    type windows).

**OnWindow**
:   The mouse cursor is over a window.

**OnTitlebar**
:   The mouse cursor is over a window's titlebar.

**OnTab**
:   The mouse cursor is over a tab.

**Double**
:   Limits this action to double-clicks only.

## Combining Modifiers

To combine two or more modifiers, just list them (space-delimited) in any order.

# KEYS

You may specify a key by its key name (for example, **a** or **space**) or by
its numeric keycode (for example, **38** or **0xf3**).

If you don't know the name of a key, you can run **xev(1)** in a terminal, push
the key, and see the name in the output. If you have some "special" keys that do
not produce a key name in the output of **xev(1)**, you can just use the keycode
(NOT the keysym!) in your keys file.

Commands can also be bound to mouse events (_N_ denotes the number of the
button, eg. _1_ is the primary button, _4_/_5_ are the wheel buttons):

**MouseN**
:   The mouse button _N_ is pressed down and held.

**ClickN**
:   The mouse button _N_ is clicked (pressed and released with no movement in
    between)

**MoveN**
:   The mouse button _N_ is currently held, the bound action is triggered as
    often as the mouse moves.

There are some special "keys" that let you bind events to non-keyboard events:

**ChangeWorkspace**
:   Fires when the workspace changes. This can be used to change backgrounds or
    do anything else you like when you switch to a new workspace. See the
    **EXAMPLES** below for one idea.

**WARNING:** Use caution with this event! For example, do NOT bind this to any
action that changes your current workspace. If you break your fluxbox with this
feature, you get to keep the pieces.

<!--
TODO: Advanced users only?

**FocusIn** / **FocusOut**
:   Fires when the focus is given to or removed from a window. It may be
    useful to combine this with the _If_ command, in the section **Special
    Commands** below.

**MouseOver** / **MouseOut**
:   Fires when the mouse cursor enters or leaves a specific area of the
    screen. It may be useful to combine this with the _On\*_ modifiers
    detailed above and/or the _If_ command.
-->

# CHAINING

Key bindings can be chained in a fashion similar to Emacs key bindings using the
syntax:

_modifiers-1_ _key-1_ _modifiers-2_ _key-2_ :_command_ \[_arguments ..._]\*

To abort a chained command part-way through typing it, press the &lt;ESC> key.

To Bind CTRL+C CTRL+X (Which means, press CTRL+C then CTRL+X) to quit fluxbox:

```
Control c Control x :Quit
```

# KEYMODES

A specific set of key mappings can be activated and de-activated on-the-fly
using what are called keymodes. The syntax to define a mapping in a keymode is:

**_keymode_: _modifiers_ _key_ :_command_ \[_arguments_ _..._]**

Where _keymode_ is any alpha-numeric string name.

When this keymode is activated (see the **KeyMode** command below), all bindings
prefaced by that keymode name become active (and all other keybindings will be
deactivated) until the keymode changes again.

# COMMANDS

Some commands have multiple names which are shown below as:
:   CMD1 | CMD2

Related commands have been grouped below as:
:   CMD1 / CMD2

The commands are broken up into sections as follows:

- Mouse Commands
- Window Commands
- Workspace Commands
- Menu Commands
- Window Manager Commands
- Special Commands

## Mouse Commands

These commands may only be bound to mouse buttons (plus modifiers), not
keystrokes. In all cases, the action finishes when the mouse button is released.

**StartMoving**
:   Start dragging to move the window.

**StartResizing** \[_corner_]
:   Start dragging to resize the window as if you had grabbed the window at the
    specified _corner_.

    By default _corner_ is **BottomRight**, but may be overridden with one of:
    :   **NearestCorner NearestEdge NearestCornerOrEdge Center TopLeft Top
        TopRight Left Right BottomLeft Bottom BottomRight**

    If **NearestCornerOrEdge** is specified the size of the corner can also be
    specified to be the larger of one or two following numbers: \[_pixel-size_
    \[_percent-size_]] or _percent-size_%, where _percent-size_ is the
    percentage of half the window width or height. If no size is given, it
    defaults to 50 pixels and 30%.

**StartTabbing**
:   Start dragging to add this window to another's tabgroup.

**ActivateTab**
:   Activates the tab underneath the mouse.

## Window Commands

These commands ordinarily affect only the currently focused window. The
**OnWindow** modifier and **ForEach** command may affect the window that is
used.

**Minimize** | **MinimizeWindow** | **Iconify**
:   Minimize the current window, equivalent to the window button.

**Maximize** | **MaximizeWindow**
:   Maximize the current window, equivalent to the window button.

**MaximizeHorizontal** / **MaximizeVertical**
:   Maximize the current window in one direction only, leaving the other
    dimension unchanged.

**Fullscreen**
:   Resize the window's content to fit the whole screen, without any window
    decoration.

**Raise** / **Lower**
:   Reorder this window to the top or bottom of the window stack, within its
    current layer. See _fluxbox(1)_ for a discussion of layers.

**RaiseLayer** / **LowerLayer** \[_offset_]
:   Raise the window up to the layer above, or lower it to the layer below. See
    _fluxbox(1)_ for a discussion of layers.

**SetLayer** _layer_
:   Move the window to the specified layer. _layer_ should be one of
    **AboveDock**, **Dock**, **Top**, **Normal**, **Bottom**, **Desktop**. See
    _fluxbox(1)_ for a discussion of layers.

**SetFocusProtection** _value_\[, _value_ ...]
:   Replaces the focus protection of the current window. _value_ has the same
    format as the '\[FocusProtection]' parameter in the apps file; see
    _fluxbox-apps(5)_. Only that window changes, and only until it closes or
    fluxbox restarts. The apps file is not changed, so windows opened later
    still follow their apps rules. **Gain** and **Refuse** only act when a
    window or tab first appears, so on an open window **Deny** and **Lock** are
    the values that matter. Use **ForEach** to change several open windows at
    once, e.g. 'ForEach {SetFocusProtection Deny} {Matches (name=vlc)}'.

**Close**
:   Close the current window, equivalent to the window button.

**Kill** | **KillWindow**
:   Close a window that's not responding to **Close**, like using **xkill(1)**.

**Shade** | **ShadeWindow**
:   Toggle the **shaded** state of the current window, equivalent to the window
    button. A **shaded** window appears as only the title bar.

**ShadeOn** / **ShadeOff**
:   Set the **shaded** state of the window to On / Off.

**Stick** | **StickWindow**
:   Toggle the **sticky** state of the current window, equivalent to the window
    button. A **sticky** window is visible on all workspaces.

**SetDecor** _decor_
:   Sets which window decorations will be shown. _decor_ has the same format as
    the '\[Deco]' parameter in the apps file. See _fluxbox-apps(5)_ for more
    info.

**ToggleDecor**
:   Toggles the presence of the window decorations (title bar, window buttons,
    and resize bar).

**NextTab** / **PrevTab**
:   Cycle to the next / previous tab in the current tab group.

**Tab** _number_
:   Cycle to the given tab in the current tab group, where **1** is the first
    tab. A negative _number_ counts from the end of the tab group (**-1** is the
    last tab, **-2** is the next-to-last, etc.).

**MoveTabRight** / **MoveTabLeft**
:   Reorder the tabs in the current tab group, swapping the current tab with the
    one to the right / left.

**DetachClient**
:   Remove the current tab from the tab group, placing it in its own window.

**ResizeTo** _width\[%]_ _height\[%]_
:   Resizes the window to the given width and height. If the value is given in
    percent, then the window size will be based on the current screen's size.

**Resize** _delta-width\[%]_ _delta-height\[%]_
:   Resizes the window relative to the current width and height. If the value is
    given in percent, then the window size will be based on the current window's
    size.

**ResizeHorizontal** _delta-width\[%]_ / **ResizeVertical** _delta-height\[%]_
:   Resizes the window in one dimension only. If the value is given in percent,
    then the window size will be based on the current window's size.

**MoveTo** _x\[%]_ _y\[%]_ \[_anchor_]
:   Moves the window to the given coordinates, given in pixels or relatively to
    the current screen size if % is specified after the value.

    If either _x_ or _y_ is set to **\***, that coordinate will be ignored, and
    the movement will only take place in one dimension.

    The default _anchor_ is the upper left corner, but this may be overridden with one of:
    :   **TopLeft Left BottomLeft Top Center Bottom TopRight Right BottomRight**

**Move** _delta-x_ _delta-y_
:   Moves the window relative to its current position. Positive numbers refer to
    right and down, and negative to left and up, respectively.

**MoveRight** _d_ / **MoveLeft** _d_ / **MoveUp** _d_ / **MoveDown** _d_
:   Moves the window relative to its current position by the number of pixels
    specified in _d_. If the number is negative, it moves in the opposite
    direction.

**TakeToWorkspace** _workspace_ / **SendToWorkspace** _workspace_
:   Sends you along with the current window to the selected workspace.
    SendToWorkspace just sends the window. The first workspace is number **1**,
    not 0.

**TakeToNextWorkspace** \[_offset_] / **TakeToPrevWorkspace** \[_offset_]
:   Sends you along with the current window to the next or previous workspace.
    If you set _offset_ to a value greater than the default of **1**, it will
    move you that number of workspaces ahead or behind. If you go beyond the end
    of the currently defined workspaces, it will wrap around to the other end
    automatically.

**SendToNextWorkspace** \[_offset_] / **SendToPrevWorkspace** \[_offset_]
:   Identical to the "TakeTo..." commands, but again this sends only the window,
    and does not move you away from your current workspace.

**SetAlpha** \[_alpha_ \[_unfocused-alpha_]]
:   Sets the alpha value of a window.

    Putting a **+** or **-** in front of the value adds or subtracts from the
    current value. A plain integer sets the value explicitly.

    no arguments
    :   Resets both focused and unfocused settings to default opacity.

    one argument
    :   Changes both focused and unfocused alpha settings.

    two arguments
    :   First value becomes the focused alpha, second becomes the unfocused
        alpha value.

**SetHead** _number_
:   Moves the window to the given display head. Only available when fluxbox has
    been compiled with Xinerama support.

**SendToNextHead** \[_offset_] / **SendToPrevHead** \[_offset_]
:   Sends the current window to the next/previous display head. If you specify
    an _offset_ greater than **1**, it will move the window that many heads. If
    this takes the window beyond the total number of heads, it will wrap around
    to the beginning.

**SetXProp** _PROP=value_
:   Sets the xproperty _PROP_ of the current window to _value_. Delete the
    content of _PROP_ by using _PROP=_.

## Workspace Commands

These commands affect the entire workspace (or "desktop" as it is sometimes
called).

**AddWorkspace** / **RemoveLastWorkspace**
:   Adds or removes a workspace from the end of the list of workspaces.

**NextWorkspace** \[_n_] / **PrevWorkspace** \[_n_] / **RightWorkspace** \[_n_] / **LeftWorkspace** \[_n_]
:   Switch to the Next / Previous workspace. All versions accept an offset value
    _n_, which defaults to **1** and refers to the number of workspaces to move
    at one time. {Next,Prev}Workspace wrap around when going past the last
    workspace, whereas {Right,Left}Workspace do not. The special offset "0" will
    toggle the former workspace for Next- and PrevWorkspace

**Workspace** _number_
:   Jumps to the given workspace _number_. The first workspace is **1**.

**NextWindow** \[{_options_}] \[_pattern_] / **PrevWindow** \[{_options_}] \[_pattern_]
:   Focuses the next / previous window in the focus list.

    _options_ is one or more of the following, space delimited:

    **static**
    :   Instead of moving in order of most-recent focus, move in order of when
        the window was opened (or, the order shown in the iconbar).

    **groups**
    :   Only include the current tab in windows with multiple tabs.

    If _pattern_ arguments are supplied, only windows that match all the
    patterns are considered - all others are skipped. See the section **CLIENT
    PATTERNS** below for more information.

    This pair of commands has a special side-effect when the keybinding used
    has a modifier - It will temporarily raise the cycled window to the front
    so you can see it, but if you continue holding down the modifier and press
    the key again (For example, keep holding "Alt" while you tap the "Tab" key
    a few times), fluxbox will lower the window again when you move on to the
    next one. This allows you to preview the windows in order, but does not
    change the order in doing so.

**NextGroup** \[{_options_}] \[_pattern_] / **PrevGroup** \[{_options_}] \[_pattern_]
:   Equivalent to NextWindow / PrevWindow above, but with the **groups** option
    forced on.

**GotoWindow** _number_ \[{_options_}] \[_pattern_]
:   Focuses and activates the window at position _number_ in the focus list. The
    _options_ and _pattern_ arguments have the same meaning as **NextWindow**
    above.

**Activate** \[_pattern_] | **Focus** \[_pattern_]
:   With _pattern_, this is an alias for **GoToWindow** 1 _pattern_. Without,
    this behaves like a window command, so that OnWindow events can change the
    focused window.

**Attach** _pattern_
:   Combines all windows that match the _pattern_ into a single tab group. See
    **CLIENT PATTERNS** for more about the _pattern_ arguments.

**FocusLeft** / **FocusRight** / **FocusUp** / **FocusDown**
:   Focus to the next window which is located in the direction specified.

**ArrangeWindows** _pattern_ / **ArrangeWindowsVertical** _pattern_ / **ArrangeWindowsHorizontal** _pattern_
:   Tries to arrange all windows on the current workspace so that they overlap
    the least amount possible. **ArrangeWindowsVertical** prefers vertical
    splits (windows side by side), whereas **ArrangeWindowsHorizontal** prefers
    horizontal splits (windows on top of eachother). See **CLIENT PATTERNS** for
    more about the _pattern_ arguments.

**ArrangeWindowsStackLeft** _pattern_ / **ArrangeWindowsStackRight** _pattern_
:   Similar to **ArrangeWindows**, these commands arrange windows on the current
    workspace. The currently focussed window is used as the _main_ window, and
    will fill half the screen, while the other windows are tiled on the other
    half of the screen as if they were tiled with ArrangeWindows.
    **ArrangeWindowsStackLeft** puts the main window on the RIGHT hand side of
    the screen, and the tiled windows are on the LEFT hand side of the screen.
    **ArrangeWindowsStackRight** puts the main window on the LEFT hand side of
    the screen, and the tiled windows are on the RIGHT hand side of the screen.

**ArrangeWindowsStackTop** _pattern_ / **ArrangeWindowsStackBottom** _pattern_
:   Behaves just like **ArrangeWindowsStackLeft** and
    **ArrangeWindowsStackRight**. **ArrangeWindowsStackBottom** places the main
    window on the TOP half of the screen, and the tiled windows on the bottom
    half of the screen. **ArrangeWindowsStackTop** places the main window on the
    BOTTOM half of the screen and the tiled windows on the top half of the
    screen.

**Unclutter** _pattern_
:   Arrange all matching windows to reduce the overall window overlap as much as
    possible. Windows are not resized. See **CLIENT PATTERNS** for more about
    the _pattern_ arguments.

**ShowDesktop**
:   Minimizes all windows on the current workspace. If they are already all
    minimized, then it restores them.

**ToggleSlitAbove**
:   Toggles the slit between its regular and the AboveDock layer

**ToggleSlitHidden**
:   Toggles the slit's autohiding state (autohide doesn't have to be enabled)

**ToggleToolbarAbove**
:   Toggles the toolbar between its regular and the AboveDock layer

**ToggleToolbarVisible**
:   Toggles the toolbar's autohiding state (autohide doesn't have to be enabled)

**Deiconify** _mode_ _destination_
:   Deiconifies windows (or, restores from a minimized state).

    Where _mode_ may be one of:

    **All**
    :   All icons across all workspaces.

    **AllWorkspace**
    :   All icons on the current workspace.

    **Last**
    :   The last icon across all workspaces.

    **LastWorkspace** (default)
    :   The last icon on the current workspace.

    And _destination_ may be one of:

    **Current** (default)
    :   Deiconify to the current workspace.

    <!--
    TODO: Leave this out until it is stable!
    **Origin**
    :   Deiconify to the window's original workspace, and moves you
        there.... sometimes?
    -->

    **OriginQuiet**
    :   Deiconify to the window's original workspace, but does so in the
        background, without moving you there.

**SetWorkspaceName** _name_ / **SetWorkspaceNameDialog**
:   Sets the name of the current workspace.

**CloseAllWindows**
:   Closes all windows on all desktops.

## Menu Commands

These commands open or close fluxbox popup menus. For more information on what
these menus contain or how to configure them, see _fluxbox(1)_.

**RootMenu**
:   Opens the root menu. See **ROOT MENU** in **fluxbox-menu(5)** for details.

**WorkspaceMenu**
:   Opens a menu showing all workspaces and windows. See **Workspace Menu** in
    **fluxbox(1)** for details.

**WindowMenu**
:   Opens a menu containing actions for the current window. See **WINDOW MENU**
    in **fluxbox-menu(5)** for details.

**ClientMenu** \[_pattern_]
:   Opens a menu that contains all windows. If you specify a _pattern_, only
    matching windows will be in the menu. Selecting a window will jump to that
    workspace and raise the window. See **CLIENT PATTERNS** below for more
    details on the _pattern_ argument.

**CustomMenu** _path_
:   Opens a custom menu file. This _path_ must be a valid menu file in the same
    format as detailed by the **ROOT MENU** section of **fluxbox-menu(5)**. A
    relative _path_ is relative to the config folder.

**HideMenus**
:   Hide all fluxbox popup menus.

## Window Manager Commands

These commands affect the Window Manager, or more than one window.

**Restart** \[_path_]
:   Restarts fluxbox. This does not close any running applications. If the
    optional _path_ is a path to an executable window manager, that manager is
    started in place of fluxbox.

**Quit** | **Exit**
:   Exits fluxbox. This will normally cause X to stop as well and terminate all
    existing applications, returning you to the login manager or console.

**Reconfig** | **Reconfigure**
:   Reloads all fluxbox configuration files including the keys file, apps file,
    and init file, if they have changed.

**SetStyle** _path_
:   Sets the current style to that given in _path_. A relative _path_, e.g.
    'styles/minimal', is taken relative to the folder of the init file in use,
    like **session.styleFile** in **fluxbox(1)**.

**ReloadStyle**
:   Reloads only the current style. Useful after editing a style which is
    currently in use.

**ExecCommand** _args ..._ | **Exec** _args ..._ | **Execute** _args ..._
:   Probably the most-used binding of all. Passes all the arguments to your
    **$SHELL** (or /bin/sh if $SHELL is not set). You can use this to launch
    applications, run shell scripts, etc. Since all arguments are passed
    verbatim to the shell, you can use environment variables, pipes, or anything
    else the shell can do. Note that processes only see environment variables
    that were set before fluxbox started (such as in **~/.fluxbox/startup**), or
    any that are set via the **Export** or **SetEnv** commands, below. See
    **fluxbox(1)** for more details on the **ENVIRONMENT** and
    **~/.fluxbox/startup** file.

**CommandDialog**
:   Pops up a dialog box that lets you type in any of these commands manually.

**SetEnv** _name_ _value_ | **Export** _name_=_value_
:   Sets an environment variable in Fluxbox. It will be passed to any
    applications spawned by any future ExecCommand commands.

**SetResourceValue** _resourcename_ _resourcevalue_ | **SetResourceValueDialog**
:   Sets a fluxbox resource value, which are normally stored in the init file.
    See _fluxbox(1)_ for more details on available resources and allowed values.

## Special Commands

These commands have special meanings or behaviors.

**MacroCmd** {_command1_} {_command2_} {_command3_} _..._
:   Allows you to execute more than one command with one keybinding. The
    commands will be executed in series. The **{** **}** brackets are literally
    required, as in the following example:

    ```
    MacroCmd {MoveTo 0 0} {ResizeTo 1280 800}
    ```

**Delay** {_command_} \[_microseconds_]
:   Delays running _command_ for the given amount of time. If the same key
    binding is activated again, the timer will be restarted.

**ToggleCmd** {_command1_} {_command2_} _..._
:   Alternates between the commands. On the first press of the bound key, runs
    _command1_. On the next press, runs _command2_.

**BindKey** _keybinding_
:   Adds the given _keybinding_ (which must be a valid key binding as defined in
    the DESCRIPTION section above) to your keys file.

**KeyMode** _keymode_ \[_return-keybinding_]
:   Activates the named _keymode_ (or, all key binding lines prefaced with the
    same _keymode_:) and deactivates all others until the _return-keybinding_
    (by default **Escape**) is pressed. The default keymode is named _default_.

**ForEach** {_command_} \[{_condition_}] | **Map** {_command_} \[{_condition_}]
:   Runs the given _command_ (normally one from the **Window Commands** section
    above) on each window. If you specify a _condition_ (See **Conditions**,
    below) the action will be limited to matching windows.

**If** {_condition_} {_then-command_} \[{_else-command_}] | **Cond**  {_condition_} {_then-command_} \[{_else-command_}]
:   If the _condition_ command returns **true**, then run the _then-command_,
    otherwise run the optional _else-command_. See **Conditions** below for more
    information on the _condition_ argument.

## Conditions

These special commands are used to match windows conditionally. They are
commonly used by the **If** and **ForEach** command.

**Matches** _pattern_
:   Returns **true** if the current window matches the given _pattern_. See
    **CLIENT PATTERNS** below for details on the _pattern_ syntax.

    If your key binding uses the **OnWindow** modifier, it matches against the
    window you clicked, not the currently focused window.

    To check other windows besides the currently focused one, see the **Every**
    and **Some** conditions below.

**Some** _condition_
:   Returns **true** if any window on any workspace (not just the currently
    focused one) matches the _condition_.

**Every** _condition_
:   Returns **true** if every window on every workspace (not just the current
    one) matches the _condition_.

**Not** _condition_
:   Returns **true** if _condition_ returns **false**, and vice-versa.

**And** {_condition1_} {_condition2_} \[{_condition3_} ...]
:   Returns **true** if and only if all given conditions return **true**.

**Or** {_condition1_} {_condition2_} \[{_condition3_} ...]
:   Returns **true** if any of the listed conditions return **true**.

**Xor** {_condition1_} {_condition2_} \[{_condition3_} ...]
:   Returns the boolean **xor** of the truth values for all conditions listed.

# CLIENT PATTERNS

Many of the more advanced commands take a _pattern_ argument, which allows you
to direct the action at a specific window or set of windows which match the
properties specified in the _pattern_.

<!-- include client-patterns.md -->

# FILES

**~/.fluxbox/keys**
:   This is the default location for the keybinding definitions.

**/usr/X11R6/include/X11/keysymdef.h**
:   X key names are in this file.

**/usr/X11R6/lib/X11/XKeysymDB**
:   X key names are also in this file.

# RESOURCES

**session.keyFile:** _location_
:   This may be set to override the location of the keybinding definitions.

# ENVIRONMENT

Remember that **ExecCommand** command can take advantage of other environment
variables if they are set before fluxbox is started, or via the **Export** or
**SetEnv** commands. For example, if **$TERM** is set, it could be use like
this:

```
Mod1 x :ExecCommand $TERM
```

For more information about environment variables, see your shell's manual.

# EXAMPLES

Here are some interesting and/or useful examples you can do with your keys file.

```
# Mod4+drag moves a window
OnWindow Mod4 Mouse1 :StartMoving

# If any xterm windows are open, cycle through them. If none are open, open
# one:
Mod4 t :If {Some Matches (xterm)} {NextWindow (xterm)} {Exec xterm}

# Set a different wallpaper on every workspace:
ChangeWorkspace :Exec fbsetbg ~/.fluxbox/bg$(xprop -root _NET_CURRENT_DESKTOP | awk '{print $3}').png

# Focusses the next window with it's xproperty 'PROP' set to 'foo'
Mod4 p Mod4 Tab :NextWindow (@PROP=foo)
```

# AUTHORS

- Jim Ramsay &lt;i.am at jimramsay com> (>fluxbox-1.0.0)
- Curt Micol &lt;asenchi at asenchi com> (>fluxbox-0.9.11)
- Tobias Klausmann &lt;klausman at users sourceforge net> (&lt;=fluxbox-0.9.11)
- Grubert &lt;grubert at users sourceforge net> (fluxbox)
- Matthew Hawkins &lt;matt at mh dropbear id au> (blackbox)
- Wilbert Berendsen &lt;wbsoft at xs4all nl> (blackbox)

# SEE ALSO

fluxbox(1) xprop(1) xev(1) xkill(1) regex(7)
