Summary: The General Graphics Interface Library.
Name: ggi-libggi-base
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
LibGGI is a graphics library that will render on many different targets.
It provides an abstracted representation of the underlying graphics system,
like SVGAlib, fbdev or X. Note that most of the targets that access those 
systems are in their own packages to keep dependencies low.
%prep
%build
%install
%clean 
%post
ldconfig
%files
%defattr(-,root,root) 
%config /usr/local/etc/ggi/libggi.conf
%config /usr/local/etc/ggi/libggimisc.conf
%config /usr/local/etc/ggi/targets/fbdev.conf
/usr/local/bin/cube3d
/usr/local/bin/monitest
/usr/local/lib/ggi/display/mansync.so
/usr/local/lib/ggi/display/fbdev.so
/usr/local/lib/ggi/display/file.so
/usr/local/lib/ggi/display/memory.so
/usr/local/lib/ggi/display/multi.so
/usr/local/lib/ggi/display/palemu.so
/usr/local/lib/ggi/display/sub.so
/usr/local/lib/ggi/display/tele.so
/usr/local/lib/ggi/display/tile.so
/usr/local/lib/ggi/display/trueemu.so
/usr/local/lib/ggi/display/linvtsw.so
/usr/local/lib/ggi/default/stubs.so
/usr/local/lib/ggi/default/color.so
/usr/local/lib/ggi/default/text_16.so
/usr/local/lib/ggi/default/text_32.so
/usr/local/lib/ggi/default/linear_1.so
/usr/local/lib/ggi/default/linear_1_r.so
/usr/local/lib/ggi/default/linear_2.so
/usr/local/lib/ggi/default/linear_4.so
/usr/local/lib/ggi/default/linear_4_r.so
/usr/local/lib/ggi/default/linear_8.so
/usr/local/lib/ggi/default/linear_16.so
/usr/local/lib/ggi/default/linear_24.so
/usr/local/lib/ggi/default/linear_32.so
/usr/local/lib/ggi/default/planar.so
/usr/local/lib/ggi/default/ilbm.so
/usr/local/lib/ggi/default/iplanar_2p.so
/usr/local/lib/ggi/default/fbdev/mga/m2164w.so
/usr/local/lib/ggi/default/fbdev/kgi/genkgi.so
/usr/local/lib/libggi.so.2.0.0
/usr/local/lib/libggi.so.2
/usr/local/lib/libggi.so
/usr/local/lib/libggimisc.so.2.0.0
/usr/local/lib/libggimisc.so.2
/usr/local/lib/libggimisc.so
/usr/local/man/man3/ggiAddFlags.3ggi
/usr/local/man/man3/ggiCheckGraphMode.3ggi
/usr/local/man/man3/ggiCheckMode.3ggi
/usr/local/man/man3/ggiCheckSimpleMode.3ggi
/usr/local/man/man3/ggiCheckTextMode.3ggi
/usr/local/man/man3/ggiClose.3ggi
/usr/local/man/man3/ggiCopyBox.3ggi
/usr/local/man/man3/ggiCrossBlit.3ggi
/usr/local/man/man3/ggiDBGetBuffer.3ggi
/usr/local/man/man3/ggiDBGetNumBuffers.3ggi
/usr/local/man/man3/ggiDrawBox.3ggi
/usr/local/man/man3/ggiDrawHLine.3ggi
/usr/local/man/man3/ggiDrawLine.3ggi
/usr/local/man/man3/ggiDrawPixel.3ggi
/usr/local/man/man3/ggiDrawVLine.3ggi
/usr/local/man/man3/ggiExit.3ggi
/usr/local/man/man3/ggiFPrintMode.3ggi
/usr/local/man/man3/ggiFillscreen.3ggi
/usr/local/man/man3/ggiFlush.3ggi
/usr/local/man/man3/ggiGetBox.3ggi
/usr/local/man/man3/ggiGetDisplayFrame.3ggi
/usr/local/man/man3/ggiGetFlags.3ggi
/usr/local/man/man3/ggiGetGCBackground.3ggi
/usr/local/man/man3/ggiGetGCClipping.3ggi
/usr/local/man/man3/ggiGetGCForeground.3ggi
/usr/local/man/man3/ggiGetGamma.3ggi
/usr/local/man/man3/ggiGetGammaMap.3ggi
/usr/local/man/man3/ggiGetHLine.3ggi
/usr/local/man/man3/ggiGetMode.3ggi
/usr/local/man/man3/ggiGetOrigin.3ggi
/usr/local/man/man3/ggiGetPalette.3ggi
/usr/local/man/man3/ggiGetPixel.3ggi
/usr/local/man/man3/ggiGetPixelFormat.3ggi
/usr/local/man/man3/ggiGetReadFrame.3ggi
/usr/local/man/man3/ggiGetVLine.3ggi
/usr/local/man/man3/ggiGetWriteFrame.3ggi
/usr/local/man/man3/ggiInit.3ggi
/usr/local/man/man3/ggiMapColor.3ggi
/usr/local/man/man3/ggiOpen.3ggi
/usr/local/man/man3/ggiPackColors.3ggi
/usr/local/man/man3/ggiPanic.3ggi
/usr/local/man/man3/ggiParseMode.3ggi
/usr/local/man/man3/ggiPrintMode.3ggi
/usr/local/man/man3/ggiPutBox.3ggi
/usr/local/man/man3/ggiPutHLine.3ggi
/usr/local/man/man3/ggiPutPixel.3ggi
/usr/local/man/man3/ggiPutVLine.3ggi
/usr/local/man/man3/ggiPutc.3ggi
/usr/local/man/man3/ggiPuts.3ggi
/usr/local/man/man3/ggiRemoveFlags.3ggi
/usr/local/man/man3/ggiSPrintMode.3ggi
/usr/local/man/man3/ggiSetDisplayFrame.3ggi
/usr/local/man/man3/ggiSetFlags.3ggi
/usr/local/man/man3/ggiSetGCBackground.3ggi
/usr/local/man/man3/ggiSetGCClipping.3ggi
/usr/local/man/man3/ggiSetGCForeground.3ggi
/usr/local/man/man3/ggiSetGamma.3ggi
/usr/local/man/man3/ggiSetGammaMap.3ggi
/usr/local/man/man3/ggiSetGraphMode.3ggi
/usr/local/man/man3/ggiSetMode.3ggi
/usr/local/man/man3/ggiSetOrigin.3ggi
/usr/local/man/man3/ggiSetPalette.3ggi
/usr/local/man/man3/ggiSetReadFrame.3ggi
/usr/local/man/man3/ggiSetSimpleMode.3ggi
/usr/local/man/man3/ggiSetTextMode.3ggi
/usr/local/man/man3/ggiSetWriteFrame.3ggi
/usr/local/man/man3/ggiUnmapPixel.3ggi
/usr/local/man/man3/ggiUnpackPixels.3ggi
/usr/local/man/man3/ggiSetColorfulPalette.3ggi
/usr/local/man/man3/ggiFlushRegion.3ggi
/usr/local/man/man3/ggiResourceAcquire.3ggi
/usr/local/man/man3/ggiResourceRelease.3ggi
/usr/local/man/man3/ggiResourceMustAcquire.3ggi
/usr/local/man/man3/ggiAddEventMask.3ggi
/usr/local/man/man3/ggiEventPoll.3ggi
/usr/local/man/man3/ggiEventRead.3ggi
/usr/local/man/man3/ggiEventSend.3ggi
/usr/local/man/man3/ggiEventsQueued.3ggi
/usr/local/man/man3/ggiGetEventMask.3ggi
/usr/local/man/man3/ggiRemoveEventMask.3ggi
/usr/local/man/man3/ggiSetEventMask.3ggi
/usr/local/man/man3/ggiJoinInputs.3ggi
/usr/local/man/man3/ggiGetc.3ggi
/usr/local/man/man3/ggiKbhit.3ggi
/usr/local/man/man6/cube3d.6
/usr/local/man/man7/libggi.7ggi

%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
