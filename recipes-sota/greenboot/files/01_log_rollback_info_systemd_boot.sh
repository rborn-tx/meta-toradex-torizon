#!/bin/sh
# ostree lists deployments newest first and marks those above the booted one as pending: after
# systemd-boot has fallen back, the update that failed is one of them.

. /usr/libexec/greenboot/greenboot-logs

if ostree admin status 2>/dev/null | grep -q ' (pending)$'; then
	log_to_console "The last update failed and you are in a rollback state."
	if [ -e "$LOGFILE" ]; then
		log_to_console "Please check the logs in $LOGFILE for more information."
	else
		log_to_console "Unfortunately the logs are unavailable, probably because the update failed before starting userspace applications."
	fi
else
	rm -rf "$LOGFILE"
fi
