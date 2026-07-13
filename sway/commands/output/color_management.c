#include <string.h>
#include "log.h"
#include "sway/commands.h"
#include "sway/config.h"
#include "sway/output.h"

struct cmd_results *output_cmd_color_management(int argc, char **argv) {
	if (!config->handler_context.output_config) {
		return cmd_results_new(CMD_FAILURE, "Missing output config");
	}

	if (!argc) {
		return cmd_results_new(CMD_INVALID, "Missing color_management argument.");
	}

	enum color_management_mode color_management;
	if (strcmp(*argv, "gpu") == 0) {
		color_management = COLOR_MANAGEMENT_GPU;
	} else if (strcmp(*argv, "kms") == 0) {
		color_management = COLOR_MANAGEMENT_KMS;
	} else if (strcmp(*argv, "kms_pipeline") == 0) {
		color_management = COLOR_MANAGEMENT_KMS_PIPELINE;
	} else {
		return cmd_results_new(CMD_INVALID, "Invalid output color_management.");
	}

	struct output_config *oc = config->handler_context.output_config;
	config->handler_context.leftovers.argc = argc - 1;
	config->handler_context.leftovers.argv = argv + 1;

	oc->color_management = color_management;
	return NULL;
}
