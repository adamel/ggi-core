Summary: Headers for developing with LibGII
Name: ggi-libgii-devel
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
Headers for developing with LibGII

%prep
%build
%install
%clean 
%post
%files
%defattr(-,root,root) 
/usr/local/include/ggi/internal/gii.h
/usr/local/include/ggi/internal/gii-dl.h
/usr/local/include/ggi/internal/gii_debug.h
/usr/local/include/ggi/input/lin_kbd.h
/usr/local/include/ggi/input/xwin.h
/usr/local/include/ggi/errors.h
/usr/local/include/ggi/gg.h
/usr/local/include/ggi/system.h
/usr/local/include/ggi/events.h
/usr/local/include/ggi/keyboard.h
/usr/local/include/ggi/gii.h
/usr/local/include/ggi/gii-unix.h
%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
