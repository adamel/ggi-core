Summary: Linux specific input modules for LibGII
Name: ggi-libgii-linux
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
Linux specific input modules for LibGII

%prep
%build
%install
%clean 
%post
%files
%defattr(-,root,root) 
/usr/local/lib/ggi/input/mouse.so
/usr/local/lib/ggi/input/linux_mouse.so
/usr/local/lib/ggi/input/linux_kbd.so
/usr/local/lib/ggi/input/linux_joy.so
/usr/local/lib/ggi/input/spaceorb.so
/usr/local/lib/ggi/input/linux_evdev.so
%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
