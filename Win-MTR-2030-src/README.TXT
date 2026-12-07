Win-MTR-2030
==========

Win-MTR-2030 is a Windows network diagnostic tool that combines traceroute-style path discovery with continuous ping statistics.

CLI examples:

    Win-MTR-2030.exe google.com
    Win-MTR-2030.exe bgp.tools -4
    Win-MTR-2030.exe bgp.tools -6
    Win-MTR-2030.exe --numeric example.com
    Win-MTR-2030.exe --report-cycles 10 1.1.1.1
    Win-MTR-2030.exe --report-seconds 30 example.com
    Win-MTR-2030.exe --gui example.com

Run `Win-MTR-2030.exe --help` for all CLI options.

Launching `Win-MTR-2030.exe` without arguments opens the GUI.

Credits:

    mtr by Travis Cross and contributors:
    https://github.com/traviscross/mtr

    WinMTR Official, the Windows port by Dragos Manac:
    https://github.com/WinMTR/WinMTR-Official

    WinMTR Redux, with IPv6 support extended by White-Tiger:
    https://github.com/White-Tiger/WinMTR

License:

    GNU General Public License version 2.
