Summary: A library to handle input from arbitrary devices. Needed by LibGGI.
Name: ggi-libgii-base
Version: 2.1b
Release: 1
Copyright: BSD
Group: System Environment/Libraries
Source: libgii.tar.gz

%description
LibGII is an input management library that is used mainly by LibGGI.
It provides an abstracted event representation of any input it can 
handle. Note that most inputs are in their own packages to keep 
dependencies low.

%prep
#%setup -n libgii

%build
#./configure --prefix=/usr
#make

%install
#make install

%clean 
#rm -rf $RPM_BUILD_ROOT
%post
ldconfig
%files
%defattr(-,root,root) 
%config /usr/local/etc/ggi/libgii.conf 
%config /usr/local/etc/ggi/filter/keytrans 
%config /usr/local/etc/ggi/filter/mouse
/usr/local/lib/libgg.so
/usr/local/lib/libgg.so.0
/usr/local/lib/libgg.so.0.0.7
/usr/local/lib/libgii.so
/usr/local/lib/libgii.so.0
/usr/local/lib/libgii.so.0.0.7
/usr/local/lib/ggi/filter/keytrans.so
/usr/local/lib/ggi/filter/mouse.so
/usr/local/lib/ggi/filter/save.so
/usr/local/lib/ggi/input/file.so
/usr/local/lib/ggi/input/null.so
/usr/local/lib/ggi/input/stdin.so
/usr/local/man/man3/giiAddEventMask.3gii
/usr/local/man/man3/giiClose.3gii
/usr/local/man/man3/giiEventPoll.3gii
/usr/local/man/man3/giiEventRead.3gii
/usr/local/man/man3/giiEventSelect.3gii
/usr/local/man/man3/giiEventSend.3gii
/usr/local/man/man3/giiEventsQueued.3gii
/usr/local/man/man3/giiExit.3gii
/usr/local/man/man3/giiGetEventMask.3gii
/usr/local/man/man3/giiInit.3gii
/usr/local/man/man3/giiJoinInputs.3gii
/usr/local/man/man3/giiOpen.3gii
/usr/local/man/man3/giiPanic.3gii
/usr/local/man/man3/giiRemoveEventMask.3gii
/usr/local/man/man3/giiSetEventMask.3gii
/usr/local/man/man7/libgii.7gii
%changelog
* Fri Oct 27 2000 Andreas Beck <becka@ggi-project.org>
- My first .spec file - please excuse any errors.
