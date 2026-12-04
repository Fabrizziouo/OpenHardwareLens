# Security Policy

## Supported versions

OpenHardwareLens is pre-release software. Security fixes are made on the `main` branch and
included in the next release.

## Reporting a vulnerability

Please **do not** open a public issue for security problems.

Report vulnerabilities privately through GitHub:
[**Report a vulnerability**](https://github.com/Fabrizziouo/OpenHardwareLens/security/advisories/new).

Include what you found, how to reproduce it, and the impact you expect. You will get an
acknowledgement as soon as possible, and we will keep you updated until a fix is released.
Reporters are credited in the advisory unless they prefer otherwise.

## Scope notes

OpenHardwareLens is designed to run without administrator or root privileges, and it does not
ship a kernel driver. Issues of particular interest:

- Anything that makes OpenHardwareLens run with more privilege than needed.
- Parsing bugs (memory safety, crashes) triggered by crafted sensor data, fixture files or
  session recordings.
- Problems in how optional privileged components (such as PawnIO) are located or loaded.
