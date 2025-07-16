import React from "react";

import SideBarComponent from "@Components/SideBarComponent";

export default function ScreenContainer({ title, children }) {
    return (
        <div class = "flex w-screen h-screen">
            <SideBarComponent />
            <div class = "flex flex-col flex-auto min-w-0 min-h-0">
                <div class = "flex-none px-10 py-6 bg-white border-b-1 border-slate-300">
                    <h1 class = "text-2xl font-bold text-slate-800 select-none">{title}</h1>
                </div>
                <div class = "flex flex-col flex-auto bg-slate-100 overflow-y-auto min-w-0 min-h-0">
                    {children}
                </div>
            </div>
        </div>
    );
}