#include "platform/platform.h"

#import <Cocoa/Cocoa.h>

// From raylib, whose header could clash with the ones of the system.
extern "C" {
void *GetWindowHandle(void);
void SetExitKey(int key);
}

static NSWindow *window;
static id<NSObject> activity;

bool platformInit() {
    window = (__bridge NSWindow *)GetWindowHandle();
    if (!window) return false;
    SetExitKey(0);  // a click gives the window the keyboard
    // No icon in the Dock and no menu bar.
    [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
    window.level = NSFloatingWindowLevel;
    window.hasShadow = NO;
    window.collectionBehavior = NSWindowCollectionBehaviorCanJoinAllSpaces |
                                NSWindowCollectionBehaviorStationary |
                                NSWindowCollectionBehaviorIgnoresCycle |
                                NSWindowCollectionBehaviorFullScreenAuxiliary;
    // Programs without focus are slowed down otherwise.
    activity = [NSProcessInfo.processInfo
        beginActivityWithOptions:NSActivityUserInitiatedAllowingIdleSystemSleep
                          reason:@"Animating the character"];
    return true;
}

bool platformCursor(int &x, int &y) {
    // From the bottom of the first screen, where the window library counts from the top.
    NSPoint cursor = NSEvent.mouseLocation;
    x = (int)cursor.x;
    y = (int)(NSScreen.screens.firstObject.frame.size.height - cursor.y);
    return true;
}

void platformTrackCursor(bool) {}
const char *platformTrackingLimit() { return nullptr; }

// The window library only follows the mouse while the window has the focus. Told every
// time, as the system reports the mouse as gone when the window starts to ignore it.
static void reportMouse(NSPoint mouse) {
    NSView *view = window.contentView;
    bool inside = NSPointInRect(mouse, view.frame);
    NSEvent *event = [NSEvent mouseEventWithType:NSEventTypeMouseMoved
                                        location:mouse
                                   modifierFlags:0
                                       timestamp:0
                                    windowNumber:window.windowNumber
                                         context:nil
                                     eventNumber:0
                                      clickCount:0
                                        pressure:0];
    if (!inside) {
        [view mouseExited:event];
        return;
    }
    [view mouseEntered:event];
    [view mouseMoved:event];
}

// Windows of a program without the focus don't come to the front by themselves.
static void bringForward() {
    static bool done = false;
    if (done || !window.visible) return;
    [window orderFrontRegardless];
    done = true;
}

// A window takes all clicks or none, so this follows the cursor.
void platformSetClickArea(int x, int y, int radius) {
    @autoreleasepool {
        bringForward();
        NSPoint mouse = window.mouseLocationOutsideOfEventStream;
        reportMouse(mouse);
        // Whoever got the press also gets the release.
        if (NSEvent.pressedMouseButtons != 0) return;
        double dx = mouse.x - x, dy = window.contentView.frame.size.height - mouse.y - y;
        bool ignores = dx * dx + dy * dy > (double)radius * radius;
        if (window.ignoresMouseEvents != ignores) window.ignoresMouseEvents = ignores;
    }
}
