def stimulus_response_agent(stimulus):
    stimulus = stimulus.strip().lower()

    rules = {
        "hot": "Turn on the fan.",
        "cold": "Turn on the heater.",
        "dark": "Turn on the lights.",
        "bright": "Turn off the lights.",
        "rain": "Close the windows.",
        "door open": "Trigger an alert.",
    }

    return rules.get(stimulus, "No predefined response.")


test_stimuli = ["hot", "cold", "dark", "rain", "door open", "unknown"]

for stimulus in test_stimuli:
    print(f"Stimulus: {stimulus} -> Response: {stimulus_response_agent(stimulus)}")
