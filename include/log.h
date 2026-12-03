#ifndef UVC_LOG_H
#define UVC_LOG_H

/*
 * Diagnostics are a build option. UVC_DEBUG=1 (uvc_debug.prx) enables the file
 * logger and every counter, timer and trace that feeds it; UVC_DEBUG=0 (uvc.prx)
 * compiles all of that out, so the plugin does no diagnostic work at all.
 */
#ifndef UVC_DEBUG
#define UVC_DEBUG 0
#endif

#if UVC_DEBUG

/*
 * File logger. Messages are queued in a ring buffer and written to
 * "<plugin path without extension>.log" by a low-priority writer thread, so
 * logging never blocks the USB control path or the video loop on Memory Stick
 * I/O and never touches the display.
 *
 * The first line of every session is the build date/time with timezone.
 */

/* module_path is the path this PRX was loaded from (main()'s argv[0]). */
int log_init(const char *module_path);
void log_printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
/* Write everything queued so far to the file immediately. */
void log_flush(void);
/* Appends one line to the log file right now (open, write, close): no ring, no writer thread,
 * so the line is on the Memory Stick before the next statement runs. For tracing a hang. */
void log_trace(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
/* Flush everything queued so far and stop the writer thread. */
void log_shutdown(void);

#define LOG(...) log_printf(__VA_ARGS__)
#define LOGNOW(...) log_trace(__VA_ARGS__)

#else /* !UVC_DEBUG */

static inline int log_init(const char *module_path) { (void)module_path; return 0; }
static inline void log_flush(void) { }
static inline void log_shutdown(void) { }

#define LOG(...) ((void)0)
#define LOGNOW(...) ((void)0)

#endif /* UVC_DEBUG */

#endif
