# php-gtk4

Native PHP extension for building desktop applications with
[GTK 4](https://gtk.org) and [libadwaita](https://gnome.pages.gitlab.gnome.org/libadwaita/).

The extension is written in C on top of the Zend API, so it needs no FFI and
works with a stock `php` binary.

> **Status:** early development. The API may change between releases.

## Requirements

- PHP 8.1 or newer, with development headers (`phpize`, `php-config`)
- GTK 4.10 or newer
- libadwaita 1.4 or newer
- A C compiler and `pkg-config`

On Debian and Ubuntu:

```sh
sudo apt install php-dev libgtk-4-dev libadwaita-1-dev pkg-config build-essential
```

On Fedora:

```sh
sudo dnf install php-devel gtk4-devel libadwaita-devel pkgconf-pkg-config gcc make
```

## Building

```sh
phpize
./configure --with-gtk4
make
sudo make install
```

Then enable the extension in your `php.ini`:

```ini
extension=gtk4
```

Check that it loads:

```sh
php -m | grep gtk4
```

## License

Released under the [MIT License](LICENSE).
