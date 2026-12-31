// Tells deskmates where the mouse is, which Wayland doesn't. Nothing is read or sent
// until deskmates connects. The imports are added when it is installed.
const INTERVAL = 16;  // milliseconds

class Cursor {
    enable() {
        this._path = GLib.build_filenamev([GLib.get_user_runtime_dir(), 'deskmates-cursor.sock']);
        this._remove();
        this._connections = [];
        this._service = new Gio.SocketService();
        this._service.add_address(Gio.UnixSocketAddress.new(this._path), Gio.SocketType.STREAM,
            Gio.SocketProtocol.DEFAULT, null);
        this._service.connect('incoming', (_service, connection) => {
            // The desktop must never wait for deskmates.
            connection.get_socket().set_blocking(false);
            this._connections.push(connection);
            this._sent = '';
            if (!this._timer)
                this._timer = GLib.timeout_add(GLib.PRIORITY_DEFAULT, INTERVAL, () => this._send());
            return true;
        });
        this._service.start();
    }

    disable() {
        if (this._timer)
            GLib.source_remove(this._timer);
        this._timer = 0;
        this._service.stop();
        this._service.close();
        this._service = null;
        this._connections.forEach(connection => connection.close(null));
        this._connections = [];
        this._remove();
    }

    _remove() {
        try {
            Gio.File.new_for_path(this._path).delete(null);
        } catch {
            // There was none.
        }
    }

    _send() {
        const [x, y] = global.get_pointer();
        const line = `${Math.round(x)} ${Math.round(y)} ${global.stage.width} ${global.stage.height}\n`;
        // Also repeated now and then, to notice when deskmates has gone.
        this._quiet = line === this._sent ? this._quiet + 1 : 0;
        if (this._quiet % 60 === 0) {
            this._connections = this._connections.filter(connection => this._write(connection, line));
            this._sent = line;
        }
        if (this._connections.length > 0)
            return GLib.SOURCE_CONTINUE;
        this._timer = 0;
        return GLib.SOURCE_REMOVE;
    }

    _write(connection, line) {
        try {
            connection.get_socket().send(new TextEncoder().encode(line), null);
            return true;
        } catch (error) {
            if (error.matches(Gio.IOErrorEnum, Gio.IOErrorEnum.WOULD_BLOCK))
                return true;
            connection.close(null);
            return false;
        }
    }
}
