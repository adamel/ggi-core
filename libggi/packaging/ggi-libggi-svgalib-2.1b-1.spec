Summary: The LibGGI SVGAlib targets
Name: ggi-libggi-svgalib
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
The LibGGI targets for rendering to SVGAlib.

%prep
%build
%install
%clean 
%post
%files
%defattr(-,root,root) 
/usr/local/lib/ggi/display/svgalib.so
/usr/local/lib/ggi/display/vgagl.so
/usr/local/lib/ggi/display/svgalib_misc.so
%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
