Summary: The LibGGI include files
Name: ggi-libggi-devel
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
The LibGGI include files

%prep
%build
%install
%clean 
%post
%files
%defattr(-,root,root) 
/usr/local/include/ggi/internal/debug.h
/usr/local/include/ggi/internal/dltypes.h
/usr/local/include/ggi/internal/ggi-dl.h
/usr/local/include/ggi/internal/ggidlinit.h
/usr/local/include/ggi/internal/ggilibinit.h
/usr/local/include/ggi/internal/structs.h
/usr/local/include/ggi/internal/internal.h
/usr/local/include/ggi/internal/plat.h
/usr/local/include/ggi/internal/misc_int.h
/usr/local/include/ggi/display/aa.h
/usr/local/include/ggi/display/directx.h
/usr/local/include/ggi/display/fbdev.h
/usr/local/include/ggi/display/file.h
/usr/local/include/ggi/display/glide.h
/usr/local/include/ggi/display/linvtsw.h
/usr/local/include/ggi/display/mansync.h
/usr/local/include/ggi/display/memory.h
/usr/local/include/ggi/display/modelist.h
/usr/local/include/ggi/display/monotext.h
/usr/local/include/ggi/display/multi.h
/usr/local/include/ggi/display/palemu.h
/usr/local/include/ggi/display/sub.h
/usr/local/include/ggi/display/svgalib.h
/usr/local/include/ggi/display/tele.h
/usr/local/include/ggi/display/tile.h
/usr/local/include/ggi/display/trueemu.h
/usr/local/include/ggi/display/vcsa.h
/usr/local/include/ggi/display/x.h
/usr/local/include/ggi/display/xf86dga.h
/usr/local/include/ggi/display/xlib.h
/usr/local/include/ggi/display/xcommon.h
/usr/local/include/ggi/default/genkgi.h
/usr/local/include/ggi/types.h
/usr/local/include/ggi/ggi.h
/usr/local/include/ggi/ggi_ext.h
/usr/local/include/ggi/ggi-unix.h
/usr/local/include/ggi/misc.h
%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
