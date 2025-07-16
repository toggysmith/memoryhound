import * as React from "react";
import { createRoot } from "react-dom/client";
import { HashRouter as Router, Routes, Route } from "react-router";

// Screens
import SummaryScreen from "@Screens/SummaryScreen";
import CumulativeMemoryScreen from "@Screens/MemoryScreen/CumulativeMemoryScreen";
import IndividualOperationsScreen from "@Screens/MemoryScreen/IndividualOperationsScreen";
import SourcesScreen from "@Screens/SourcesScreen";
import TracingScreen from "@Screens/TracingScreen";

createRoot(document.body).render(
	<Router>
		<Routes>
			<Route path = "/" element = {<SummaryScreen />} />
			<Route path = "/summary_screen" element = {<SummaryScreen />} />
			<Route path = "/memory_screen/cumulative_memory_screen" element = {<CumulativeMemoryScreen />} />
			<Route path = "/memory_screen/individual_operations_screen" element = {<IndividualOperationsScreen />} />
			<Route path = "/sources_screen" element = {<SourcesScreen />} />
			<Route path = "/tracing_screen" element = {<TracingScreen />} />
		</Routes>
	</Router>
);
