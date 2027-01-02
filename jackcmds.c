/*
 * Copyright (C) 2025-2026 Luc Hondareyte
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 */

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <jack/jack.h>

extern jack_client_t *client;

void list_ports(void) {
	const char **ports;
	const char **port;

	/* Get AUDIO input ports */
	ports = jack_get_ports(client, NULL, JACK_DEFAULT_AUDIO_TYPE, JackPortIsInput);
	if (ports) {
		for (port = ports; *port; port++) {
			printf("playback: %s\n", *port);
		}
		jack_free(ports); 
	}

	/* Get AUDIO output ports */
	ports = jack_get_ports(client, NULL, JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput);
	if (ports) {
		for (port = ports; *port; port++) {
			printf("capture: %s\n", *port);
		}
		jack_free(ports); 
	}

	/* Get MIDI input ports */
	ports = jack_get_ports(client, NULL, JACK_DEFAULT_MIDI_TYPE, JackPortIsInput);
	if (ports) {
		for (port = ports; *port; port++) {
			printf("midi_in: %s\n", *port);
		}
		jack_free(ports); 
	}

	/* Get MIDI output ports  */
	ports = jack_get_ports(client, NULL, JACK_DEFAULT_MIDI_TYPE, JackPortIsOutput);
	if (ports) {
		for (port = ports; *port; port++) {
			printf("midi_out: %s\n", *port);
		}
		jack_free(ports); 
	}
}

void list_connections(void) {
	const char **ports; 
	const char **connections;

	ports = jack_get_ports(client, NULL, NULL, JackPortIsOutput);
	if (ports == NULL) {
		return;
	}

	/* Get connexions for each port */
	for (int i = 0; ports[i] != NULL; i++) {
		connections = jack_port_get_all_connections(client, jack_port_by_name(client, ports[i]));
		if (connections != NULL) {
			for (int j = 0; connections[j] != NULL; j++) {
				fprintf(stdout, "%s -> %s\n", ports[i], connections[j]);
			}
			jack_free(connections);
		} 
	}
	jack_free(ports);
}

int connect_ports(const char *src, const char *dst) {
	if (jack_connect(client, src, dst)) {
		fprintf(stderr, "Error: cannot connect %s to %s\n", src, dst);
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}

int disconnect_ports(const char *src, const char *dst) {
	if (jack_disconnect(client, src, dst)) {
		fprintf(stderr, "Error: cannot disconnect %s from %s\n", src, dst);
		return EXIT_FAILURE;
	}
	return EXIT_SUCCESS;
}

int disconnect_all(void) {
	const char **ports; 
	const char **connections;
	int rc = EXIT_SUCCESS;

	ports = jack_get_ports(client, NULL, NULL, 0);
	if (ports == NULL) {
		return EXIT_SUCCESS;
	}

	/* Get connexions for each port */
	for (int i = 0; ports[i] != NULL; i++) {
		connections = jack_port_get_all_connections(client, jack_port_by_name(client, ports[i]));
		if (connections != NULL) {
			for (int j = 0; connections[j] != NULL; j++) {
				rc += disconnect_ports(connections[j], ports[i]);
			}
			jack_free(connections);
		} 
	}
	jack_free(ports);
	if (rc != 0)
		rc = EXIT_FAILURE;
	return rc;
}

int connect_all(void) {
	const char **i_ports;
	const char **o_ports;

	/* AUDIO ports */
	i_ports = jack_get_ports(client, NULL, JACK_DEFAULT_AUDIO_TYPE, JackPortIsInput);
	o_ports = jack_get_ports(client, NULL, JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput);

	if (i_ports && o_ports) {
		int in = 0;
		for (int out = 0; (i_ports[in] != NULL) && (o_ports[out] != NULL); out++) {
			jack_port_t *port = jack_port_by_name(client, o_ports[out]);
			if (port == NULL || (jack_port_flags(port) & JackPortIsPhysical)) {
				continue;
			}
			connect_ports(o_ports[out], i_ports[in]);
			in++;
		}
	}
	jack_free(i_ports);
	jack_free(o_ports);

	/* MIDI ports */
	i_ports = jack_get_ports(client, NULL, JACK_DEFAULT_MIDI_TYPE, JackPortIsInput);
	o_ports = jack_get_ports(client, NULL, JACK_DEFAULT_MIDI_TYPE, JackPortIsOutput);

 	if (i_ports && o_ports) {
		int out = 0;
		for (int in = 0; (i_ports[in] != NULL) && (o_ports[out] != NULL); in++) {
			jack_port_t *port = jack_port_by_name(client, i_ports[in]);
			if (port == NULL || (jack_port_flags(port) & JackPortIsPhysical)) {
				continue;
			}
			connect_ports(o_ports[out], i_ports[in]);
			out++;
		}
	}
	jack_free(i_ports);
	jack_free(o_ports);
	return 0;
}

