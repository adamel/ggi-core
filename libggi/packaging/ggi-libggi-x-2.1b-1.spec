Summary: The LibGGI X targets
Name: ggi-libggi-x
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
The LibGGI targets for rendering to X servers.

%prep
%build
%install
%clean 
%post
%files
%defattr(-,root,root) 
/usr/local/lib/ggi/display/X.so
/usr/local/lib/ggi/display/Xlib.so
/usr/local/lib/ggi/display/xf86dga.so
/usr/local/lib/ggi/display/X_misc.so
%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
