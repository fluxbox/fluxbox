title: fluxbox-apps
section: 5
date: 2015-02-08
source: fluxbox
volume: Fluxbox Manual
author: Jim Ramsay

# NAME

fluxbox-apps - per-window attribute configuration for fluxbox(1)

# SYNOPSIS

~/.fluxbox/apps

# SYNTAX

Variable parameters are shown in emphasis: _argument_

All other characters shown are required verbatim. Whitespace is only required to
delimit words, but it is fine to add more whitespace.

# DESCRIPTION

It is possible to force an application to always have the same dimensions,
position, and other settings when it is first launched. These settings are saved
in the 'apps' file.

Most simple settings can be saved using the "Remember..." submenu of the window
menu, which can usually be opened with a right-click on the titlebar. More
advanced features require manually editing the 'apps' file. This may include
using **GROUP SECTIONS** to set up automatic window tab groups.

You do not need to "reload" fluxbox after editing the apps file, the changes
should be rescanned when the next window is opened.

The file is made up of two main types of sections, apps and groups, detailed
below.

# APP SECTIONS

**\[app]** sections provide settings for individual application windows.

These sections begin with a line of the format
:   **\[app]** **(**_pattern_**)** **{**_count_**}**

The _pattern_ can be one or more patterns which match windows. For more details,
see **CLIENT PATTERNS**. If you specify more than one _pattern_, they must ALL
match for the settings to be applied.

The **{**_count_**}** is optional. If specified, then the entry will only match
at most that many windows at any time. If omitted, the default is to apply the
settings to all matching windows.

This opening **\[apps]** line is followed by any number of settings for the
application. See **SETTINGS** for more details.

Each of these sections ends with the single line
:   **\[end]**

# TRANSIENT SECTIONS

**\[transient]** sections provide settings for "dialogs".

This is the same as the **\[app]** section, but applies to transient windows.
Transient windows have a WM\_TRANSIENT\_FOR property. This will apply to all
modal and several other dialogs which have a "leader" they remain above.
Notably, open/save dialogs fall into this category.

# GROUP SECTIONS

The primary purpose of **\[group]** sections is to group windows together. All
windows in a group will be tabbed together automatically.

These sections begin with a line of the format
:   **\[group]** **(**_pattern_**)**

Where the _pattern_ item is optional. If specified, this pattern must match for
the group to take effect. It is common to use non-window-specific patterns such
as **(workspace)** here. See **CLIENT PATTERNS** for more details.

This is followed by any number of **\[app]** lines. These have a similar format
to the **\[app]** section detailed above in **APP SECTIONS**, but do not contain
any settings and do not have an associated **\[end]** line.

Like this
:   **\[app]** **(**_pattern_**)**

This section may also contain settings that are applied to every window in the
group. See the **SETTINGS** section for details.

As with **\[app]** sections, each of these sections ends with the single line
:   **\[end]**

# SETTINGS

These settings may be stored in the 'apps' file. A settings line must appear
inside either an **\[app]** or **\[group]** section.

The general format is
:   **\[**_setting_**]** **{**_value_**}**

All allowed values are described below, except for _bool_ which can simply have
the value **yes** or **no**, which enables or disables the associated setting,
respectively.

**\[Workspace]** {_number_}
:   Forces the application to open on the _number_ workspace specified.
    Workspaces are set by number, beginning with 0.

**\[Jump]** {_bool_}
:   Changes the active workspace to the remembered one when the application is
    opened. This is only useful when used in conjunction with _\[Workspace]_.
    See **EXAMPLES**.

**\[Head]** {_number_}
:   Forces the application to open on the _number_ head specified (see
    **MULTI-MONITOR** in **fluxbox**(1)).

**\[Layer]** {_number_}
:   Specify the layer to open the window on (by number). Each layer has a
    number. The named ones are: 2-AboveDock, 4-Dock, 6-Top, 8-Normal, 10-Bottom,
    12-Desktop.

**\[Dimensions]** {_width\[%]_ _height\[%]_}
:   Opens the application with the specified _width_ and _height_, in pixels. If
    the value is given in percent, then the window size will be based on the
    current screen's size.

**\[IgnoreSizeHints]** {_bool_}
:   Some Applications restrict the aspect ratio, minimum or maximum size of
    windows. Setting this key "yes" will make fluxbox ignore those constraints.
    **NOTICE** that bad client implementations may hard depend on these
    constraints (by blindly using their geometry in unsave calculations, causing
    div-by-zero segfaults etc.)

**\[Position]** (_anchor_) {_X\[%]_ _Y\[%]_}
:   Position the application at a particular spot. By default the upper-left
    corner is placed at screen coordinates (_X_,_Y_). If you specify an
    _anchor_, say BottomRight, then the lower-right corner of the window is
    positioned (_X_,_Y_) pixels from the lower-right corner of the screen. If
    the value is given in percent, then the coordinates will be based on the
    current screen's size.

    _anchor_ may be set to one of:
    :   **TopLeft Left BottomLeft Top Center Bottom TopRight Right BottomRight**

**\[Deco]** {_value_}
:   Specify the decoration state. There are several predefined _value_ sets:

    **NORMAL**
    :   Standard decorations

    **NONE**
    :   No decorations

    **BORDER**
    :   Like NONE except keep the X window border

    **TAB**
    :   Like BORDER except keep external tabs (if enabled)

    **TINY**
    :   Titlebar with only an iconify button

    **TOOL**
    :   Titlebar only

    The _value_ may also be a bitmask for finer-grained control. The bits are,
    from (1&lt;&lt;0) to (1&lt;&lt;10): Titlebar, Handle/Grips, Border, Iconify
    Button, Maximize Button, Close Button, Menu Button, Sticky Button, Shade
    Button, External Tabs, Focus Enabled.

**\[Shaded]** {_bool_}
:   Whether the window is Shaded (rolled-up) or not.

**\[Tab]** {_bool_}
:   Whether the window has tabs enabled.

**\[FocusNewWindow]** {_bool_}
:   **DEPRECATED!** Please use FocusProtection "Gain" or "Refuse" instead.

    If enabled, a new window will grab X focus as soon as it is opened. If
    disabled, a new window will not grab X focus as soon as it is opened.

**\[FocusProtection]** {_value_ \[,_value_ \[, ...]] }
:   Comma separated list of focus controlling flags. _value_ may be:

    **None**
    :   Regular behavior

    **Gain**
    :   A new window will grab X focus as soon as it is opened.

    **Refuse**
    :   A new window will not grab X focus as soon as it is opened.

    **Deny**
    :   The window is not allowed to claim focus while it is opened.

    **Lock**
    :   No window is allowed to claim the focus while this window has it.

    Please notice that technically, windows may still obtain the focus which
    is then however reverted by the WM. In case you're very unlucky, a key
    event may thus still go to the wrong window.

    To change the protection of a window that is already open, use the
    SetFocusProtection command described in fluxbox-keys(5). It changes only
    that window, not this file.

**\[FocusHidden]** {_bool_}
:   If enabled, the window will not appear in _NextWindow_/_PrevWindow_ lists.

**\[IconHidden]** {_bool_}
:   If enabled, the window will not appear in the icon area of the toolbar.

**\[Hidden]** {_bool_}
:   A shortcut for setting both **FocusHidden** and **IconHidden** at the same
    time.

**\[Sticky]** {_bool_}
:   Specify if an application should be sticky (shown on all workspaces) or not.

**\[Minimized]** {_bool_}
:   Application should start minimized

**\[Maximized]** {_value_}
:   Application should start maximized. _value_ may be:

    **yes**
    :   Fully maximized

    **horz**
    :   Horizontally maximized

    **vert**
    :   Vertically maximized

    **no**
    :   Not maximized

**\[Fullscreen]** {_bool_}
:   Application should start in fullscreen mode (fully maximized without any
    decorations).

**\[Close]** {_bool_}
:   Save settings on close. By default, application settings are not updated
    when a window is closed.

**\[Alpha]** {_value_ \[_value_]}
:   Set the alpha value for this window. If two values are given, they
    correspond to the focused and unfocused transparency, respectively. One
    number only will be used for both values. _value_ is an integer between 0
    and 255.

# CLIENT PATTERNS

<!-- include client-patterns.md -->

# FILES

**~/.fluxbox/apps**
:   This is the default location for the application settings.

# RESOURCES

**session.appsFile:** _location_
:   This may be set to override the location of the application settings.

# EXAMPLES

Here are some interesting and/or useful examples you can do with your apps file.

```
# Put the first two windows which end with 'term' on workspace 1
[app] (name=.*[tT]erm) {2}
  [Workspace]   {1}
[end]

# Center kate with a specific size, and update these values when the window is
# closed.
[app] (name=kate)
  [Dimensions]  {1022 747}
  [Position]    (CENTER) {0 0}
  [Close]       {yes}
[end]

# When starting konqueror, jump to workspace 1 first and start it there.
[app] (name=konqueror)
  [Workspace]   {1}
  [Jump]        {yes}
[end]

# start all aterm without decorations
[app] (name=aterm)
  [Deco]        {NONE}
[end]

# a group with the gimp dock and toolbox
# appears on layer 4 (bottom)
[group]
  [app] (name=gimp) (role=gimp-dock)
  [app] (name=gimp) (role=gimp-toolbox)
  [Layer]       {4}
[end]
```

# AUTHORS

- Jim Ramsay &lt;i.am at jimramsay com> (>fluxbox-1.0.0)
- Curt Micol &lt;asenchi at asenchi com> (>fluxbox-0.9.11)
- Tobias Klausmann &lt;klausman at users sourceforge net> (&lt;=fluxbox-0.9.11)
- Grubert &lt;grubert at users sourceforge net> (fluxbox)
- Matthew Hawkins &lt;matt at mh dropbear id au> (blackbox)
- Wilbert Berendsen &lt;wbsoft at xs4all nl> (blackbox)

# SEE ALSO

fluxbox(1) xprop(1) regex(7)
