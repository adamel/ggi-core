Summary: The LibGGI textmode targets
Name: ggi-libggi-text
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
The LibGGI targets for rendering to text consoles.

%prep
%build
%install
%clean 
%post
%files
%defattr(-,root,root) 
/usr/local/lib/ggi/display/monotext.so
/usr/local/lib/ggi/display/terminfo.so
/usr/local/lib/ggi/display/vcsa.so
%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
