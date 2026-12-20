title: fluxbox-remote
section: 1
date: 2015-02-08
source: fluxbox
volume: Fluxbox Manual
author: Mark Tiefenbruck

# NAME

fluxbox-remote - command line access to key commands for fluxbox(1)

# SYNOPSIS

**fluxbox-remote** _command_

# DESCRIPTION

_fluxbox-remote(1)_ is designed to allow scripts to execute most key commands
from _fluxbox(1)_. _fluxbox-remote(1)_ will only work with _fluxbox(1)_: its
communications with _fluxbox(1)_ are not standardized in any way. It is
recommended that a standards-based tool such as _wmctrl(1)_ be used whenever
possible, in order for scripts to work with other window managers.

# CAVEATS

_fluxbox-remote(1)_ uses the X11 protocol to communicate with _fluxbox(1)_.
Therefore, it is possible for any user with access to the _X(7)_ server to use
_fluxbox-remote(1)_. For this reason, several key commands have been disabled.
Users should be aware of the security implications when enabling
_fluxbox-remote(1)_, especially when using a forwarded _X(7)_ connection.

# RESOURCES

session.screen0.allowRemoteActions: &lt;boolean>
:   This resource in ~/.fluxbox/init must be set to 'true' in order for
    _fluxbox-remote(1)_ to function. Please read the **CAVEATS** first.

# ENVIRONMENT

In order to communicate with _fluxbox(1)_, the DISPLAY environment variable must
be set properly. Usually, the value should be ':0.0'.

# AUTHORS

This man page written by Mark Tiefenbruck &lt;mark at fluxbox.org>

# SEE ALSO

fluxbox(1) fluxbox-keys(5) wmctrl(1)
