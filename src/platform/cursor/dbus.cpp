#ifdef __linux__

#include "platform/cursor/dbus.h"

#include <dlfcn.h>

#include <cstdint>
#include <type_traits>

const int SESSION_BUS = 0, TYPE_TEXT = 's', NO_MORE = 0;
const int CALL_TIME = 2000;  // milliseconds

// Functions of libdbus, without the dbus_ in front.
static struct {
    void *(*bus_get_private)(int bus, void *error);
    const char *(*bus_get_unique_name)(void *connection);
    void (*connection_set_exit_on_disconnect)(void *connection, unsigned exit);
    void *(*connection_send_with_reply_and_block)(void *connection, void *message, int time, void *error);
    unsigned (*connection_send)(void *connection, void *message, uint32_t *serial);
    unsigned (*connection_read_write)(void *connection, int time);
    void *(*connection_pop_message)(void *connection);
    void (*connection_close)(void *connection);
    void (*connection_unref)(void *connection);
    void *(*message_new_method_call)(const char *program, const char *path, const char *interface,
                                     const char *method);
    void *(*message_new_method_return)(void *call);
    unsigned (*message_is_method_call)(void *message, const char *interface, const char *method);
    unsigned (*message_append_args)(void *message, int type, ...);
    unsigned (*message_get_args)(void *message, void *error, int type, ...);
    void (*message_unref)(void *message);
} dbus;

static bool loadLibrary() {
    void *library = dlopen("libdbus-1.so.3", RTLD_NOW | RTLD_LOCAL);
    if (!library) return false;
    bool complete = true;
    auto load = [&](auto &function, const char *name) {
        function = (std::decay_t<decltype(function)>)dlsym(library, name);
        complete = complete && function;
    };
#define LOAD(name) load(dbus.name, "dbus_" #name)
    LOAD(bus_get_private);
    LOAD(bus_get_unique_name);
    LOAD(connection_set_exit_on_disconnect);
    LOAD(connection_send_with_reply_and_block);
    LOAD(connection_send);
    LOAD(connection_read_write);
    LOAD(connection_pop_message);
    LOAD(connection_close);
    LOAD(connection_unref);
    LOAD(message_new_method_call);
    LOAD(message_new_method_return);
    LOAD(message_is_method_call);
    LOAD(message_append_args);
    LOAD(message_get_args);
    LOAD(message_unref);
#undef LOAD
    return complete;
}

bool DBus::connect() {
    static const bool loaded = loadLibrary();
    if (!loaded) return false;
    connection = dbus.bus_get_private(SESSION_BUS, nullptr);
    if (!connection) return false;
    dbus.connection_set_exit_on_disconnect(connection, false);
    return true;
}

DBus::~DBus() {
    if (!connection) return;
    dbus.connection_close(connection);
    dbus.connection_unref(connection);
}

std::string DBus::ownName() const { return dbus.bus_get_unique_name(connection); }

bool DBus::call(const Method &method, const std::vector<std::string> &arguments) {
    void *message = dbus.message_new_method_call(method.program.c_str(), method.path.c_str(),
                                                 method.interface.c_str(), method.name.c_str());
    for (const std::string &argument : arguments) {
        const char *text = argument.c_str();
        dbus.message_append_args(message, TYPE_TEXT, &text, NO_MORE);
    }
    void *reply = dbus.connection_send_with_reply_and_block(connection, message, CALL_TIME, nullptr);
    dbus.message_unref(message);
    if (reply) dbus.message_unref(reply);
    return reply != nullptr;
}

bool DBus::receive(const std::string &interface, const std::string &method, int milliseconds,
                   std::string &text) {
    text.clear();
    void *message = dbus.connection_pop_message(connection);
    if (!message) {
        if (!dbus.connection_read_write(connection, milliseconds)) return false;
        message = dbus.connection_pop_message(connection);
    }
    if (!message) return true;

    const char *argument;
    if (dbus.message_is_method_call(message, interface.c_str(), method.c_str()) &&
        dbus.message_get_args(message, nullptr, TYPE_TEXT, &argument, NO_MORE)) {
        text = argument;
        void *reply = dbus.message_new_method_return(message);
        dbus.connection_send(connection, reply, nullptr);
        dbus.message_unref(reply);
    }
    dbus.message_unref(message);
    return true;
}

#endif
