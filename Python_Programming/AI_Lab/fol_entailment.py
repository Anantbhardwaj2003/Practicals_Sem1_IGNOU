import itertools


def entails(query, knowledge_base, domain, interpretations):
    """
    A KB entails query if every finite interpretation satisfying the KB
    also satisfies the query.
    """
    models = []

    for interpretation in interpretations:
        kb_satisfied = all(
            sentence(domain, interpretation) for sentence in knowledge_base
        )
        if kb_satisfied:
            models.append(interpretation)
            if not query(domain, interpretation):
                return False, models

    return True, models


domain = ("a", "b")


def implication(x, y):
    return not x or y


def knowledge_base_rule(domain, interpretation):
    # forall x (P(x) -> Q(x)).
    p = interpretation["P"]
    q = interpretation["Q"]
    return all(
        implication(p[constant], q[constant])
        for constant in domain
    )


def knowledge_base_fact(domain, interpretation):
    return interpretation["P"]["a"]


knowledge_base = [knowledge_base_rule, knowledge_base_fact]


def query_q_a(domain, interpretation):
    return interpretation["Q"]["a"]


interpretations = []
for p_values in itertools.product((False, True), repeat=len(domain)):
    for q_values in itertools.product((False, True), repeat=len(domain)):
        interpretations.append({
            "P": dict(zip(domain, p_values)),
            "Q": dict(zip(domain, q_values)),
        })

result, kb_models = entails(query_q_a, knowledge_base, domain, interpretations)

print("Knowledge base:")
print("1. forall x (P(x) -> Q(x))")
print("2. P(a)")
print("Query: Q(a)")
print("Finite domain:", domain)
print("Number of models satisfying the KB:", len(kb_models))
print("KB entails query:", result)
