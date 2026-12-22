dnl config.m4 for extension gtk4

PHP_ARG_WITH([gtk4],
  [for GTK 4 and libadwaita support],
  [AS_HELP_STRING([--with-gtk4],
    [Include GTK 4 and libadwaita support])])

if test "$PHP_GTK4" != "no"; then
  PKG_CHECK_MODULES([GTK4], [gtk4 >= 4.10 libadwaita-1 >= 1.4])

  PHP_EVAL_INCLINE([$GTK4_CFLAGS])
  PHP_EVAL_LIBLINE([$GTK4_LIBS], [GTK4_SHARED_LIBADD])

  AC_DEFINE([HAVE_GTK4], [1], [Have GTK 4 and libadwaita support])

  PHP_NEW_EXTENSION([gtk4], m4_normalize([
      gtk4.c
      src/adw.c
      src/multi_layout.c
      src/tabs.c
      src/closure.c
      src/containers.c
      src/controls.c
      src/css.c
      src/file_dialog.c
      src/enums.c
      src/gio.c
      src/object.c
      src/value.c
      src/widget.c
      src/window.c
    ]),
    [$ext_shared],,
    [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1])

  PHP_ADD_BUILD_DIR([$ext_builddir/src])
  PHP_ADD_INCLUDE([$ext_srcdir])
  PHP_SUBST([GTK4_SHARED_LIBADD])
fi
